"""Generate PPT: Hollow Knight Action System Fixes"""
from pptx import Presentation
from pptx.util import Inches, Pt, Emu
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN
import os

prs = Presentation()
prs.slide_width = Inches(13.333)
prs.slide_height = Inches(7.5)

W = prs.slide_width
H = prs.slide_height

# Color palette
BG_DARK = RGBColor(0x1A, 0x1A, 0x2E)
BG_SLIDE = RGBColor(0x22, 0x22, 0x3A)
TEXT_WHITE = RGBColor(0xEE, 0xEE, 0xFF)
TEXT_ACCENT = RGBColor(0x80, 0xC0, 0xFF)
TEXT_RED = RGBColor(0xFF, 0x6B, 0x6B)
TEXT_GREEN = RGBColor(0x6B, 0xFF, 0x9F)
TEXT_YELLOW = RGBColor(0xFF, 0xD9, 0x3D)
CODE_BG = RGBColor(0x2D, 0x2D, 0x44)


def dark_bg(slide):
    """Set slide background to dark color."""
    bg = slide.background
    fill = bg.fill
    fill.solid()
    fill.fore_color.rgb = BG_SLIDE


def add_title(slide, text, top=Inches(0.3), left=Inches(0.5), size=Pt(36)):
    txBox = slide.shapes.add_textbox(left, top, W - Inches(1), Inches(0.8))
    tf = txBox.text_frame
    tf.word_wrap = True
    p = tf.paragraphs[0]
    p.text = text
    p.font.size = size
    p.font.bold = True
    p.font.color.rgb = TEXT_WHITE
    return tf


def add_body(slide, text, top, left=Inches(0.7), width=None, size=Pt(20)):
    if width is None:
        width = W - Inches(1.4)
    txBox = slide.shapes.add_textbox(left, top, width, Inches(5))
    tf = txBox.text_frame
    tf.word_wrap = True
    p = tf.paragraphs[0]
    p.text = text
    p.font.size = size
    p.font.color.rgb = TEXT_WHITE
    p.line_spacing = Pt(28)
    return tf


def add_code(slide, code_text, top, left=Inches(0.7), width=None, size=Pt(14)):
    if width is None:
        width = W - Inches(1.4)
    h = code_text.count('\n') * Pt(18).inches + Inches(0.5)
    h = max(h, Inches(0.6))
    shape = slide.shapes.add_shape(
        1,  # MSO_SHAPE.RECTANGLE
        left, top, width, h
    )
    shape.fill.solid()
    shape.fill.fore_color.rgb = CODE_BG
    shape.line.fill.background()
    tf = shape.text_frame
    tf.word_wrap = True
    tf.margin_left = Inches(0.15)
    tf.margin_top = Inches(0.1)
    tf.margin_bottom = Inches(0.1)
    for i, line in enumerate(code_text.strip().split('\n')):
        if i == 0:
            p = tf.paragraphs[0]
        else:
            p = tf.add_paragraph()
        p.text = line
        p.font.size = size
        p.font.name = 'Consolas'
        p.font.color.rgb = TEXT_GREEN
        p.line_spacing = Pt(19)
    return shape


def add_bullet(slide, items, top, left=Inches(0.7), width=None, size=Pt(20)):
    if width is None:
        width = W - Inches(1.4)
    txBox = slide.shapes.add_textbox(left, top, width, Inches(5))
    tf = txBox.text_frame
    tf.word_wrap = True
    for i, item in enumerate(items):
        if i == 0:
            p = tf.paragraphs[0]
        else:
            p = tf.add_paragraph()
        p.text = item
        p.font.size = size
        p.font.color.rgb = TEXT_WHITE
        p.line_spacing = Pt(28)
        p.level = 0
    return tf


# ============================================================
# SLIDE 1: Title
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])  # blank
bg = slide.background
fill = bg.fill
fill.solid()
fill.fore_color.rgb = BG_DARK

add_title(slide, "Hollow Knight — 角色动作系统修复", top=Inches(2.0), left=Inches(1.0), size=Pt(44))
add_body(slide, "剑气方向 BUG | IDLE/WALK 动画 | 精灵加载回退机制", top=Inches(3.0), left=Inches(1.0), size=Pt(22))
add_body(slide, "2026-05-17", top=Inches(4.0), left=Inches(1.0), size=Pt(18))

# ============================================================
# SLIDE 2: Problem Overview
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "问题概览")
add_bullet(slide, [
    "1. 剑气 BUG：平A后换方向 → 斩击特效/碰撞箱跟着翻转",
    "2. IDLE / WALK 无动画：静止和移动时角色不显示动画（只有跳跃有动画）",
    "3. WALK 精灵路径错误：加载了 Sprites/Knight/Walk/ 而非 Sprites/Player/Run/",
    "4. SDL_image 未初始化：IMG_Init(IMG_INIT_PNG) 缺失",
    "5. ATTACK 精灵加载失败无错误提示",
], top=Inches(1.6), size=Pt(21))

# ============================================================
# SLIDE 3: Fix 1 - Attack Direction Snapshot
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "修复1：剑气方向快照")
add_bullet(slide, [
    "问题：getNailHitbox() + 斩击特效渲染 使用实时的 lookDir/facing",
    "原因：方向键一改，facing/lookDir 立即变化，特效跟着翻转",
    "修复：新增 attackFacing + attackLookDir，攻击瞬间快照方向",
], top=Inches(1.3), size=Pt(19))

add_code(slide, "// Player.h - 新增成员\n"
                 "Facing attackFacing = Facing::RIGHT;\n"
                 "LookDir attackLookDir = LookDir::HORIZONTAL;",
         top=Inches(2.6))

add_code(slide, "// Player.cpp - startAttack() 中快照\n"
                 "void Player::startAttack() {\n"
                 "    attackTimer = ATTACK_DURATION;\n"
                 "    attackCooldown = ATTACK_DURATION + ATTACK_COOLDOWN;\n"
                 "    attackFacing = facing;      // ← 快照\n"
                 "    attackLookDir = lookDir;    // ← 快照\n"
                 "    hitEnemyIds.clear();\n"
                 "}",
         top=Inches(3.3))

add_code(slide, "// getNailHitbox() / render() 中：用 attackLookDir/attackFacing\n"
                 "// 替换原来的 lookDir/facing，攻击期间方向锁定不变",
         top=Inches(5.0),
         size=Pt(14))

# ============================================================
# SLIDE 4: Fix 2 - Animation State Machine
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "修复2：IDLE/WALK 动画状态机")
add_bullet(slide, [
    "问题A（跳跃顶点空隙）：vy in [-1.5, 1.5] 时 !onGround 为真，但既不符合 JUMP 也不符合 FALL，穿透到默认 IDLE",
    "修复：改为 vy <= 1.5 → JUMP，其余 !onGround → FALL，消除死角",
    "问题B（动画帧残留）：从一次性动画(ATTACK/HURT)回到 IDLE/WALK 时帧号不重置",
    "修复：离开 action 动画时也重置 animFrame/animTimer",
], top=Inches(1.3), size=Pt(18))

add_code(slide, "// 修复前\n"
                 "} else if (!onGround && vy < -1.5f) {\n"
                 "    target = ...JUMP;\n"
                 "} else if (!onGround && vy > 1.5f) {\n"
                 "    target = ...FALL;\n"
                 "}\n"
                 "// vy 在 [-1.5, 1.5] 时 → target 保持默认 IDLE！",
         top=Inches(3.0))

add_code(slide, "// 修复后\n"
                 "} else if (!onGround && vy <= 1.5f) {\n"
                 "    target = ...JUMP;  // 上升+顶点\n"
                 "} else if (!onGround) {\n"
                 "    target = ...FALL;  // 下落\n"
                 "}",
         top=Inches(4.3))

add_code(slide, "// 动画重置：改为进入 OR 离开 action 动画时均重置\n"
                 "if (target != currentAnim) {\n"
                 "    if (isAction(target) || isAction(currentAnim)) {\n"
                 "        animTimer = 0; animFrame = 0;\n"
                 "    }\n"
                 "}",
         top=Inches(5.6))

# ============================================================
# SLIDE 5: Fix 3 - WALK Path + IMG_Init
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "修复3：WALK 路径 + SDL_image 初始化")
add_bullet(slide, [
    "WALK 旧路径: Sprites/Knight/Walk/Walk_*.PNG (错误)",
    "WALK 新路径: Sprites/Player/Run/1.PNG ~ 8.PNG (正确)",
    "SDL_image 未调用 IMG_Init(IMG_INIT_PNG)，PNG 加载不可靠",
    "ATTACK 加载失败时无 printf 错误提示（已补充）",
], top=Inches(1.3), size=Pt(19))

add_code(slide, "// SpriteSheet.cpp - 旧代码\n"
                 "loadPlayerAnimFmt(PlayerAnim::WALK, \"../Knight/Walk\",\n"
                 "                  \"Walk_\", \".PNG\", 1, 8);\n"
                 "// 新代码\n"
                 "loadPlayerAnimSeq(PlayerAnim::WALK, \"Run\", 8);",
         top=Inches(2.8))

add_code(slide, "// Game.cpp - init() 中添加\n"
                 "IMG_Init(IMG_INIT_PNG);",
         top=Inches(3.8))

add_code(slide, "// ATTACK 加载添加错误日志\n"
                 "if (s) { setPlayerTex(...); }\n"
                 "else { printf(\"Failed to load: %s\\n\", path); }",
         top=Inches(4.5))

# ============================================================
# SLIDE 6: Fix 4 - Procedural Fallback
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "修复4：程序化精灵回退机制")
add_bullet(slide, [
    "核心思路：PNG 加载完成后，遍历所有 13 个动画的每个帧 × 2 朝向",
    "任何为 nullptr 的纹理槽 → 用 drawKnight() 程序化生成精灵填充",
    "控制台打印 WARNING，显示哪些动画使用了回退",
    "确保角色永远有可见精灵，不会因为 PNG 加载失败而隐身",
], top=Inches(1.3), size=Pt(19))

add_code(slide, "// genPlayerSprites() 末尾新增\n"
                 "for (int a = 0; a < 13; ++a) {\n"
                 "    for (int f = 0; f < frameCount; ++f) {\n"
                 "        for (int d = 0; d < 2; ++d) {\n"
                 "            if (mPlayerTex[a][f][d] == nullptr) {\n"
                 "                SDL_Surface* s = makeSurface(48, 56);\n"
                 "                drawKnight(s, f, (PlayerAnim)a);\n"
                 "                setPlayerTex(...);  // 程序化精灵\n"
                 "            }\n"
                 "        }\n"
                 "    }\n"
                 "    if (missing > 0) printf(\"WARNING: ...\");\n"
                 "}",
         top=Inches(2.6), size=Pt(14))

# ============================================================
# SLIDE 7: WALK Animation Full Trace
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "WALK 动画完整链路")
add_bullet(slide, [
    "[1] 加载: loadPlayerAnimSeq(WALK, \"Run\", 8) → Sprites/Player/Run/1~8.PNG",
    "[2] 回退: 若PNG失败 → drawKnight() 程序化生成 48x56 精灵",
    "[3] 定义: mPlayerAnims[WALK] = {8帧, 每8帧切换, 循环}",
    "[4] 触发: onGround && vx != 0 → target = WALK",
    "[5] 帧进: animTimer++ → 每8帧 animFrame++ → 到8后循环回0",
    "[6] 取图: mPlayerTex[1][animFrame%8][facingRight?0:1]",
    "[7] 渲染: SDL_RenderCopyF 绘制为 36x72",
], top=Inches(1.3), size=Pt(17))

# ============================================================
# SLIDE 8: All Changes Summary
# ============================================================
slide = prs.slides.add_slide(prs.slide_layouts[6])
dark_bg(slide)
add_title(slide, "修改文件总览")

add_code(slide, "Player.h        + attackFacing, attackLookDir 成员\n"
                 "Player.cpp      attack方向快照 | 动画状态机修复 | 跳跃空隙修复\n"
                 "Game.cpp        + IMG_Init(IMG_INIT_PNG)\n"
                 "SpriteSheet.cpp WALK路径修正 | ATTACK错误日志 | 程序化回退",
         top=Inches(1.5), size=Pt(16))

add_bullet(slide, [
    "编译验证: VS2022 Debug x64 → 0 错误, 编译成功",
    "运行时诊断: 控制台查看 WARNING / Failed to load 信息",
    "保底机制: 即使全部 PNG 加载失败, 程序化精灵仍可保证角色可见",
], top=Inches(2.8), size=Pt(18))

# ============================================================
# Save
# ============================================================
out_path = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                         "HollowKnight_ActionSystem_Fixes.pptx")
prs.save(out_path)
print(f"PPT saved to: {out_path}")
