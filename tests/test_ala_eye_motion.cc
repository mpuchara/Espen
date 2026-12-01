#include "../firmware/ala_eye_motion.h"
#include <cassert>
#include <cstdint>
using namespace espen;
int main() {
    assert(!PupilAt(EyeMotionMode::Hidden,0,0,76,44,0,0).visible);
    assert(!PupilAt(EyeMotionMode::Listening,0,0,76,5,0,0).visible);
    auto l=PupilAt(EyeMotionMode::Listening,0,0,76,54,0,0);
    auto r=PupilAt(EyeMotionMode::Listening,0,1,76,54,0,0);
    assert(l.visible && r.visible && l.x>r.x);
    auto idle=PupilAt(EyeMotionMode::Idle,0,0,76,54,0,0);
    assert(l.w<idle.w && l.h<idle.h);
    assert(PupilAt(EyeMotionMode::Speaking,0,0,76,54,0,0).x !=
           PupilAt(EyeMotionMode::Speaking,640,0,76,54,0,0).x);
    assert(PupilAt(EyeMotionMode::Touch,0,0,76,54,-26,0).x <
           PupilAt(EyeMotionMode::Touch,0,0,76,54,26,0).x);
    for(int m=1;m<=5;++m) for(int w=34;w<=100;w+=3)
        for(int h=26;h<=80;h+=3) for(uint32_t t=0;t<7000;t+=173)
            for(int i=0;i<2;++i) {
                auto p=PupilAt(static_cast<EyeMotionMode>(m),t,i,w,h,26,-16);
                assert(p.visible && p.x>=0 && p.y>=0);
                assert(p.w>0 && p.h>0 && p.x+p.w<=w && p.y+p.h<=h);
            }
    auto wrap=PupilAt(EyeMotionMode::Thinking,UINT32_MAX,0,76,54,0,0);
    assert(wrap.visible && wrap.x>=0 && wrap.y>=0);
}
