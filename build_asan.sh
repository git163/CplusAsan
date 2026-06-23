#!/usr/bin/env bash
# build_asan.sh
# 一键构建启用 AddressSanitizer 的版本到 build-asan/ 目录。
# 每次运行都会先清空构建目录，避免旧缓存/对象文件导致诡异问题。
#
# 用法：
#   ./build_asan.sh                # 清空后重新构建
#   ./build_asan.sh -G Ninja       # 透传给 cmake 的额外参数

set -euo pipefail

BUILD_DIR="build-asan"

echo "==> 清空构建目录: ${BUILD_DIR}"
rm -rf "${BUILD_DIR}"

echo "==> 配置 ASan 构建目录: ${BUILD_DIR}"
cmake -S . -B "${BUILD_DIR}" -DENABLE_ASAN=ON -DENABLE_TSAN=OFF "$@"

echo "==> 开始构建 ASan 版本"
cmake --build "${BUILD_DIR}" -j

echo ""
echo "==> ASan 构建完成"
echo "    可执行文件: ${BUILD_DIR}/CplusAsan"
echo "    运行示例:   ${BUILD_DIR}/CplusAsan heap-overflow-write"
