#!/usr/bin/env bash
# run_sanitizer_demos.sh
# 批量运行 ASan / TSan 示例，并生成 Markdown 报告。

set -u

# 可执行文件路径
ASAN_BIN="./build-asan/CplusAsan"
TSAN_BIN="./build-tsan/CplusAsan"

# 报告输出目录与文件
REPORT_DIR="reports"
TIMESTAMP=$(date +%Y%m%d_%H%M%S)
REPORT_FILE="${REPORT_DIR}/sanitizer_demos_report_${TIMESTAMP}.md"
DETAILS_FILE="${REPORT_DIR}/.sanitizer_demos_details_${TIMESTAMP}.tmp"

# 示例列表
ASAN_DEMOS=(
    heap-overflow-write
    heap-overflow-read
    use-after-free
    double-free
    stack-overflow
    global-overflow
    memory-leak
    iterator-invalidation
)

TSAN_DEMOS=(
    data-race
)

# 检测操作系统，用于处理 macOS 不支持 leak detection 的情况
OS_TYPE=$(uname -s)

# ---------------------------------------------------------------------------
# 工具函数
# ---------------------------------------------------------------------------

ensure_report_dir() {
    if [[ ! -d "${REPORT_DIR}" ]]; then
        mkdir -p "${REPORT_DIR}"
    fi
}

# 运行单个 demo。
# 参数：$1=bin  $2=demo  $3=sanitizer
# 将 demo 输出写入 DETAILS_FILE，最后把退出码打印到 stdout。
run_demo() {
    local bin="$1"
    local demo="$2"
    local sanitizer="$3"

    {
        echo ""
        echo "### ${demo} (${sanitizer})"
        echo ""

        local output
        local exit_code
        output=$("${bin}" "${demo}" 2>&1)
        exit_code=$?

        # 写入输出（限制前 40 行，避免报告过大）
        echo "\`\`\`"
        echo "${output}" | head -40
        local line_count
        line_count=$(echo "${output}" | wc -l)
        if [[ ${line_count} -gt 40 ]]; then
            echo "... (truncated, total ${line_count} lines)"
        fi
        echo "\`\`\`"
        echo ""
        echo "- exit code: ${exit_code}"

        # 提取关键摘要
        local summary
        summary=$(echo "${output}" | grep -E "ERROR:|SUMMARY:|WARNING:|ThreadSanitizer: reported" | head -5)
        if [[ -n "${summary}" ]]; then
            echo "- 关键摘要："
            echo "${summary}" | sed 's/^/  /'
        fi
    } >> "${DETAILS_FILE}"

    echo "${exit_code}"
}

# ASan 结果判断。
# 返回：0=检测到问题，1=未检测到，2=当前平台跳过
check_asan_result() {
    local demo="$1"
    local exit_code="$2"

    # memory-leak 在 macOS 上 ASan 不支持泄漏检测
    if [[ "${demo}" == "memory-leak" && "${OS_TYPE}" == "Darwin" ]]; then
        if [[ "${exit_code}" == "134" ]]; then
            return 0
        fi
        return 2
    fi

    # ASan 发现错误后通常会以 SIGABRT（128+6=134）退出
    if [[ "${exit_code}" == "134" ]]; then
        return 0
    fi
    return 1
}

# TSan 结果判断。
check_tsan_result() {
    local exit_code="$1"
    if [[ "${exit_code}" == "134" ]]; then
        return 0
    fi
    return 1
}

# 根据结果状态生成表格行文本
format_table_row() {
    local demo="$1"
    local sanitizer="$2"
    local status="$3"
    local exit_code="$4"
    echo "| ${demo} | ${sanitizer} | ${status} | ${exit_code} |"
}

# ---------------------------------------------------------------------------
# 主流程
# ---------------------------------------------------------------------------

ensure_report_dir

# 检查二进制是否存在
if [[ ! -x "${ASAN_BIN}" ]]; then
    echo "❌ 未找到 ASan 二进制：${ASAN_BIN}" >&2
    echo "请先执行：" >&2
    echo "  cmake -S . -B build-asan -DENABLE_ASAN=ON" >&2
    echo "  cmake --build build-asan -j" >&2
    exit 1
fi

if [[ ! -x "${TSAN_BIN}" ]]; then
    echo "❌ 未找到 TSan 二进制：${TSAN_BIN}" >&2
    echo "请先执行：" >&2
    echo "  cmake -S . -B build-tsan -DENABLE_TSAN=ON" >&2
    echo "  cmake --build build-tsan -j" >&2
    exit 1
fi

# 先收集结果
RESULT_ROWS=()
PASSED=0
FAILED=0
SKIPPED=0

# 初始化空 details 文件
: > "${DETAILS_FILE}"

# 运行 ASan 示例
for demo in "${ASAN_DEMOS[@]}"; do
    echo "Running ASan demo: ${demo} ..."
    exit_code=$(run_demo "${ASAN_BIN}" "${demo}" "ASan")

    check_asan_result "${demo}" "${exit_code}"
    result=$?

    if [[ ${result} -eq 0 ]]; then
        RESULT_ROWS+=("$(format_table_row "${demo}" "ASan" "✅ 检测到问题" "${exit_code}")")
        ((PASSED++))
    elif [[ ${result} -eq 2 ]]; then
        RESULT_ROWS+=("$(format_table_row "${demo}" "ASan" "⚠️  当前平台不支持（macOS leak detection 未实现）" "${exit_code}")")
        ((SKIPPED++))
    else
        RESULT_ROWS+=("$(format_table_row "${demo}" "ASan" "❌ 未检测到问题" "${exit_code}")")
        ((FAILED++))
    fi
done

# 运行 TSan 示例
for demo in "${TSAN_DEMOS[@]}"; do
    echo "Running TSan demo: ${demo} ..."
    exit_code=$(run_demo "${TSAN_BIN}" "${demo}" "TSan")

    if check_tsan_result "${exit_code}"; then
        RESULT_ROWS+=("$(format_table_row "${demo}" "TSan" "✅ 检测到问题" "${exit_code}")")
        ((PASSED++))
    else
        RESULT_ROWS+=("$(format_table_row "${demo}" "TSan" "❌ 未检测到问题" "${exit_code}")")
        ((FAILED++))
    fi
done

# ---------------------------------------------------------------------------
# 写入最终报告
# ---------------------------------------------------------------------------

{
    echo "# Sanitizer 示例运行报告"
    echo ""
    echo "- 生成时间: $(date '+%Y-%m-%d %H:%M:%S')"
    echo "- 运行环境: ${OS_TYPE}"
    echo "- ASan 二进制: ${ASAN_BIN}"
    echo "- TSan 二进制: ${TSAN_BIN}"
    echo ""
    echo "## 摘要"
    echo ""
    echo "| 用例 | Sanitizer | 结果 | 退出码 |"
    echo "|---|---|---|---|"
    for row in "${RESULT_ROWS[@]}"; do
        echo "${row}"
    done
    echo ""
    echo "## 汇总"
    echo ""
    echo "- ✅ 检测到问题：${PASSED}"
    echo "- ⚠️  跳过（平台限制）：${SKIPPED}"
    echo "- ❌ 未检测到问题：${FAILED}"
    echo "- 总计：$((PASSED + SKIPPED + FAILED))"
    echo ""
    echo "## 详细输出"
} > "${REPORT_FILE}"

cat "${DETAILS_FILE}" >> "${REPORT_FILE}"
rm -f "${DETAILS_FILE}"

echo ""
echo "报告已生成: ${REPORT_FILE}"

if [[ ${FAILED} -gt 0 ]]; then
    exit 1
fi
exit 0
