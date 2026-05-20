# 太阳高度角计算器 (Solar Elevation Angle Calculator)

基于 C++17 / Win32 API 的 GUI 程序，输入经纬度与日期时间即可计算太阳高度角、方位角及中间天文量。**零外部依赖**，仅需 clang++ 或 MSVC 编译即可。

## 公式

| 变量 | 公式 |
|------|------|
| 赤纬 δ | −23.45° × cos[ 360° × (N + 10) / 365 ] |
| 均时差 EoT | 9.87 sin(2B) − 7.53 cos(B) − 1.5 sin(B),  B = 360°(N−81)/365 |
| 时角 ω | 15° × (LST − 12) |
| 高度角 α | sin α = sin φ sin δ + cos φ cos δ cos ω |
| 方位角 A | 球面三角导出（北=0°，顺时针增加） |

> Spencer, J.W. (1971). *Fourier series representation of the position of the sun.*

## 依赖

- 支持 **C++17** 的编译器：Clang 9+ / GCC 9+ / MSVC 2019+
- **Windows SDK**（Win32 环境自带，无需额外安装）
- 无第三方库依赖

## 编译 & 运行

### 方法一：直接编译（无需 CMake）

```powershell
# 使用 clang++（推荐）
clang++ -std=c++17 -O2 -Wall -Wextra -o solar_elevation_calc.exe src\main.cpp src\solarcalculator.cpp -lcomctl32 -luser32 -lgdi32 -luuid -lkernel32

# 或使用 MSVC
cl /std:c++17 /O2 /EHsc /Fe:solar_elevation_calc.exe src\main.cpp src\solarcalculator.cpp /link comctl32.lib user32.lib gdi32.lib
```

### 方法二：使用 CMake

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### 方法三：使用 Makefile

```bash
make          # 编译
make run      # 编译并运行
```

## 运行

双击 `solar_elevation_calc.exe`，或在终端运行：

```bash
./solar_elevation_calc.exe
```

## 项目结构

```
solar_elevation_calc/
├── CMakeLists.txt                  # CMake 构建
├── Makefile                        # GNU Make 构建
├── compile.bat                     # 一键编译脚本
├── README.md
└── src/
    ├── main.cpp                    # Win32 GUI 入口 + 窗口过程
    ├── solarcalculator.h           # 计算类声明
    └── solarcalculator.cpp         # 天文计算实现
```

## 使用说明

| 输入 | 范围 | 说明 |
|------|------|------|
| 经度 | −180° ~ +180° | 东经为正 |
| 纬度 | −90° ~ +90° | 北纬为正 |
| 日期 | 任意 | 日历控件选择 |
| 时刻 | 00:00:00 ~ 23:59:59 | 本地时间 |
| UTC 偏移 | −12 ~ +14 小时 | 中国 = +8.0 |

| 输出 | 说明 |
|------|------|
| 太阳高度角 | 地平线以上为正，以下为负 |
| 太阳方位角 | 北=0°，东=90°，南=180°，西=270° |
| 赤纬 | 太阳直射纬度 |
| 时角 | 正午=0°，下午为正 |
| 均时差 | 真太阳时与平太阳时之差（分钟） |
