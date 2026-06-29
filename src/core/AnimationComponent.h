#pragma once

template<typename AnimEnum, int MaxAnims>
struct AnimSet {
    int frameCounts[MaxAnims]{};
    int frameDurations[MaxAnims]{};
    bool loops[MaxAnims]{};
};

template<typename AnimEnum, int MaxAnims>
class AnimationComponent {
public:
    AnimEnum currentAnim{};
    int animFrame = 0;

    void init(const AnimSet<AnimEnum, MaxAnims>& cfg) { mCfg = &cfg; }

    void setAnim(AnimEnum target) {
        if (target != currentAnim) {
            bool wasOneShot = !mCfg->loops[static_cast<int>(currentAnim)];
            bool isOneShot  = !mCfg->loops[static_cast<int>(target)];
            if (wasOneShot || isOneShot) {
                mTimer = 0;
                animFrame = 0;
            }
            currentAnim = target;
        }
    }

    void tick() {
        int idx = static_cast<int>(currentAnim);
        int dur = mCfg->frameDurations[idx];
        if (dur <= 0) dur = 10;
        ++mTimer;
        if (mTimer >= dur) {
            mTimer = 0;
            ++animFrame;
            int maxF = mCfg->frameCounts[idx];
            if (maxF <= 0) maxF = 1;
            if (animFrame >= maxF) {
                if (mCfg->loops[idx]) animFrame = 0;
                else animFrame = maxF - 1;
            }
        }
    }

    void reset() { mTimer = 0; animFrame = 0; }

private:
    const AnimSet<AnimEnum, MaxAnims>* mCfg = nullptr;
    int mTimer = 0;
};
