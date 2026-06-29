# 🎮 Hollow Knight Mini

从零手写的 2D 动作平台跳跃游戏，复刻《空洞骑士》(Hollow Knight) 核心玩法。

纯 C++17 + SDL2，无第三方游戏引擎。

---

## 🕹️ 已实现功能

### 角色操控

- 行走 / 跑动：左右方向键或 WASD 移动
- 跳跃：可变跳跃高度，提前松键可跳得更低
- 二段跳：空中可再跳一次
- 土狼时间（Coyote Time）：离开平台边缘 6 帧内仍可起跳
- 跳跃缓冲（Jump Buffer）：落地前 6 帧按下跳跃键，落地时自动起跳
- 壁抓（Wall Cling）：碰触攀爬墙壁时缓慢滑落
- 壁跳（Wall Jump）：贴墙时跳跃可反向弹开
- 爬梯：靠近梯子按跳跃键上下攀爬

### 战斗系统

- 骨钉攻击（J 键）：支持水平 / 上挑 / 下劈三个方向
- 法术技能（X/C 键）：消耗 33 灵魂发射远程弹幕，四个方向
- 灵魂系统：击中敌人 +11 灵魂，被动每 2 秒 +1，上限 99
- 无敌帧：受伤后 1.5 秒无敌 + 闪烁效果
- 击退：受伤时角色被弹飞
- 同一攻击不重复命中同一敌人

### 敌人 AI

- 近战敌人：巡逻 → 检测玩家进入 200px 范围 → 追击 → 接触伤害
- 远程敌人：巡逻 → 检测玩家进入 320px 范围 → 停止并发射弹幕
- 碰撞转向：碰墙自动掉头
- 每个敌人有独立巡逻区间
- 敌人受伤后短暂闪烁并击退

### 地图要素

- 实体地面：不可穿透
- 单向平台：可从下方跳上，只能从上方落下
- 攀爬墙壁：可壁抓和壁跳
- 梯子：可攀爬

---

## 🏗️ 项目架构

```
src/
├── main.cpp                    # 程序入口
├── core/
│   ├── Config.h                # 全局常量配置（所有数值参数）
│   ├── Entity.h                # 实体基类（Player/Enemy 继承）
│   ├── InputManager.h/cpp      # 输入管理（持续按住 / 边缘触发）
│   └── AnimationComponent.h    # 模板动画组件（编译期多态）
├── engine/
│   ├── Engine.h/cpp            # SDL2 窗口 & 渲染器封装
│   └── ResourcePath.h/cpp      # 资源路径解析
├── game/
│   └── GameMode.h/cpp          # 游戏主控制器（核心编排层）
├── entities/
│   ├── Player.h/cpp            # 玩家逻辑（移动、攻击、动画状态机）
│   └── Enemy.h/cpp             # 敌人 AI（近战/远程、巡逻/追击）
├── systems/
│   ├── PhysicsSystem.h/cpp     # 物理系统（重力、AABB 碰撞）
│   ├── CombatSystem.h/cpp      # 战斗系统（伤害判定四阶段）
│   └── ProjectileSystem.h/cpp  # 弹幕系统（移动、碰撞、生命周期）
├── world/
│   ├── Map.h/cpp               # 瓦片地图（60×35，碰撞检测）
│   └── EnemySpawner.h          # 敌人出生点配置（header-only）
├── render/
│   ├── SpriteManager.h/cpp     # 精灵管理（PNG加载 + 程序化生成）
│   ├── Camera.h/cpp            # 相机跟随（Lerp 平滑 + 边界钳制）
│   └── UIRenderer.h/cpp        # HUD（HP 面具 + 灵魂槽）
└── audio/
    └── AudioManager.h/cpp      # 音频管理（SDL_mixer 封装）
```

### 设计理念

- **组合优于继承**：`GameMode` 不继承任何基类，通过组合持有全部子系统
- **数据驱动配置**：所有可调参数集中在 `Config.h` 的 namespace 中，无魔法数字
- **系统化设计**：物理、战斗、弹幕各自封装为独立静态类，数据与行为分离
- **固定帧率游戏循环**：60 FPS，每帧依次执行 输入 → 更新 → 渲染
- **GameMode 为组合根**：持有 Engine、AudioManager、InputManager、CombatSystem、ProjectileSystem、UIRenderer、SpriteManager、Map、Player、Camera、Enemy 列表、弹幕列表，是整个游戏的核心编排者

### 数据流

```
用户输入 → InputManager → Player.handleInput()
                              ↓
                         Player.update()
                           ├── PhysicsSystem::applyGravity()
                           ├── PhysicsSystem::moveAndCollide() ← Map
                           └── 壁抓/爬梯/地面检测 ← Map
                              ↓
                    Enemy.update() × N
                      ├── AI: 巡逻/追击/射击 (基于距离的状态机)
                      └── PhysicsSystem::moveAndCollide() ← Map
                              ↓
                    ProjectileSystem::update() × 2 (玩家 + 敌人弹幕)
                      └── 移动 + 碰撞检测 + 边界剔除 ← Map
                              ↓
                    CombatSystem::resolve()
                      ├── ① 骨钉碰撞盒 vs 敌人
                      ├── ② 玩家弹幕 vs 敌人
                      ├── ③ 敌人弹幕 vs 玩家
                      └── ④ 敌人接触 vs 玩家
                              ↓
                    Camera::update(玩家位置) — Lerp 平滑跟随
                              ↓
                    渲染: Map → Enemies → Projectiles → Player → UI
```

---

## 🔧 构建说明

### 依赖

- **SDL2**：窗口、渲染、事件
- **SDL2_image**：PNG 图片加载
- **SDL2_mixer**：音频播放（WAV 格式）
- **vcpkg**：包管理（推荐），安装 `sdl2`, `sdl2-image`, `sdl2-mixer` 的 `x64-windows-static` 版本

### 环境要求

- Windows 10/11
- Visual Studio 2022（MSVC）
- CMake 3.20+

### 构建步骤

```bash
# 1. 安装依赖（通过 vcpkg）
vcpkg install sdl2:x64-windows-static sdl2-image:x64-windows-static sdl2-mixer:x64-windows-static

# 2. 配置 CMake
mkdir build_vs && cd build_vs
cmake .. -G "Visual Studio 17 2022" -A x64

# 3. 编译
cmake --build . --config Release

# 4. 运行
./Release/HollowKnight.exe
```

资源文件夹 `hollow-knight-resource-main/` 需放在可执行文件的上两级目录（程序通过 `SDL_GetBasePath()` 自动定位）。也可修改 `src/engine/ResourcePath.cpp` 中的相对路径。

---

## 🎮 操作说明

- `←` `→` / `A` `D`：左右移动
- `↑` / `W`：向上看 / 爬梯上
- `↓` / `S`：向下看 / 爬梯下
- `Space` / `Z` / `K`：跳跃
- `J`：骨钉攻击（方向取决于 ↑↓ 键）
- `X` / `C`：法术技能（发射灵魂弹幕）
- `Esc`：退出游戏

---

## 📐 关键参数

- 窗口分辨率：800×600
- 地图大小：1920×1120（60×35 瓦片，每瓦片 32px）
- 帧率：60 FPS（固定帧延迟 16.7ms）
- 重力加速度：0.28 px/frame²（偏慢，营造 Hollow Knight 的漂浮感）
- 跳跃初速：-37.5 px/frame（高跳跃力）
- 最大下落速度：9.0 px/frame
- 壁滑速度：1.5 px/frame（缓慢下滑）
- 行走速度 / 跑动速度：3.5 / 6.0 px/frame
- 土狼时间 / 跳跃缓冲：各 6 帧
- 无敌帧：90 帧（1.5 秒）
- 骨钉持续帧 / 冷却帧：15 / 10
- 灵魂上限：99，法术消耗 33，击中回复 11
- 法术弹幕速度：7.0 px/frame，持续 90 帧
- 近战敌人检测范围：200px，远程敌人：320px
- 相机 Lerp 系数：0.12（平滑跟随）

---

## 📦 项目文件

```
HollowKnight/
├── README.md
├── CMakeLists.txt                  # CMake 构建配置
├── src/                            # 源代码（约 2500 行 C++）
├── hollow-knight-resource-main/    # 游戏资源（约 2000 个文件）
│   ├── Sprites/Player/             #   玩家精灵帧动画 PNG
│   ├── Sprites/Knight/Attack/     #   攻击特效 sprite sheet
│   ├── Audios/                     #   音效资源 WAV/MP3
│   └── Readme.md
└── build_vs/                       # Visual Studio 构建输出
```

---

## ⚠️ 声明

- 本项目仅用于**学习研究** C++ 游戏开发与 SDL2 编程
- 游戏资源（`hollow-knight-resource-main/`）来源于网络，**版权归原作方所有**
- 请勿将资源用于商业用途，尊重原作者版权

---

## 📚 适合学习的内容

通过阅读本项目源码，你可以学习到：

- **C++17 现代特性**：`constexpr` 配置常量、模板编程、lambda 表达式
- **游戏循环设计**：固定帧率的主循环（输入 → 更新 → 渲染）
- **2D 平台跳跃物理**：AABB 碰撞检测与分离、单向平台、土狼时间、跳跃缓冲、壁抓壁跳
- **动画系统**：模板化的泛型帧动画组件 `AnimationComponent<Enum, N>`，编译期多态，零虚函数开销
- **敌人 AI**：基于距离检测的有限状态机（巡逻 ↔ 追击 ↔ 攻击）
- **SDL2 全栈使用**：窗口创建、硬件加速渲染、键盘输入、PNG 图片加载、WAV 音频播放
- **程序化精灵生成**：用 `fillCircle`、`fillOval`、`fillTriangle`、`drawLine` 等像素级原语手绘角色和瓦片
- **混合渲染策略**：PNG 资源加载优先，加载失败时自动 fallback 到程序化生成
- **CMake + vcpkg 构建**：静态链接的 Windows 桌面应用构建流程
