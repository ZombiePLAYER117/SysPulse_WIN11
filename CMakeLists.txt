# 1. 声明 CMake 的最低版本要求（Qt6 建议 3.16 以上）
cmake_minimum_required(VERSION 3.16)

# 2. 定义项目名称、版本和编程语言
project(SysPulse-Qt VERSION 1.0 LANGUAGES CXX)

# 3. 开启 Qt 的“黑科技”自动处理
# MOC: 处理信号槽 (Signals & Slots)
# UIC: 把 .ui 界面文件转成 C++ 代码
# RCC: 把图片等资源打包进 exe
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 4. 指定 C++ 标准（C++17 足够现代且好用）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 5. 寻找 Qt 库
# 我们目前需要 Widgets (界面) 和 Charts (折线图)
find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

# 6. 把你所有的源代码、头文件、界面文件都列出来
# 建议后期按我说的 src/ 目录存放，现在可以先简单点
file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/*.h"
    "ui/*.ui"
    "resources.rc"
)

# 7. 生成可执行文件
# WIN32 参数的作用：运行程序时不弹出那个黑乎乎的 CMD 窗口
add_executable(SysPulse-Qt WIN32 ${SOURCES})

# 8. 链接 Qt 的库文件（这一步不写，编译会报 LNK 错误）
target_link_libraries(SysPulse-Qt PRIVATE 
    Qt6::Widgets 
    Qt6::Charts
)

# 9. 针对 Windows 的特殊配置（可选，保证兼容性）

# 定义一个安装路径（比如在你的 build 目录下创建一个 dist 文件夹）
set(OUTPUT_DIR "${CMAKE_BINARY_DIR}/dist")

# 1. 安装你的可执行文件
install(TARGETS ${PROJECT_NAME} DESTINATION ${OUTPUT_DIR})

# 2. 自动调用 windeployqt 的逻辑
find_package(Qt6 REQUIRED COMPONENTS Core) # 确保找到了 Qt
get_target_property(_qmake_executable Qt6::qmake IMPORTED_LOCATION)
get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)

# 寻找 windeployqt 程序
find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")

# 在安装后执行打包命令
install(CODE "
    execute_process(COMMAND \"${WINDEPLOYQT_EXECUTABLE}\" \"${OUTPUT_DIR}/${PROJECT_NAME}.exe\")
")