#pragma once
#include <algorithm>
#include <cstdint>

namespace espen {
// Visual-only motion, inspired by Hero's independently moving pupils.
// Original integer implementation; no audio, sensors, timers or allocations.
enum class EyeMotionMode { Hidden, Idle, Listening, Thinking, Speaking, Touch };
struct PupilGeometry {
    bool visible=false;
    int x=0,y=0,w=0,h=0;
};
inline int EyeTriangle(uint32_t time, uint32_t period, int amplitude) {
    const auto p=time%period;
    const auto half=period/2;
    return p<half ? -amplitude+static_cast<int>(2*amplitude*p/half)
                  : amplitude-static_cast<int>(2*amplitude*(p-half)/half);
}
inline PupilGeometry PupilAt(EyeMotionMode mode, uint32_t time, int eye,
                              int width, int height, int gaze_x, int gaze_y) {
    if(mode==EyeMotionMode::Hidden || width<34 || height<26) return {};
    int w=std::clamp(width/4,8,19), h=std::clamp(height/2,10,26);
    int dx=0,dy=0;
    const int side=eye==0?1:-1;
    switch(mode) {
        case EyeMotionMode::Idle:
            dx=EyeTriangle(time,4200,6)+gaze_x/4;
            dy=EyeTriangle(time+900u,6200,3)+gaze_y/4;
            break;
        case EyeMotionMode::Listening:
            // Converging eyes with a restrained, smooth inward orbit.
            w=std::max(8,w-3);h=std::max(10,h-4);
            dx=side*(4+EyeTriangle(time,1600,2));
            dy=EyeTriangle(time+400u,1600,3);
            break;
        case EyeMotionMode::Thinking:
            dx=7+EyeTriangle(time,2400,3);
            dy=-4+EyeTriangle(time+600u,2400,2);
            break;
        case EyeMotionMode::Speaking:
            dx=EyeTriangle(time,1280,6);
            dy=EyeTriangle(time+320u,1280,3);
            h=std::clamp(h+side*EyeTriangle(time,960,2),10,height-12);
            break;
        case EyeMotionMode::Touch:
            dx=gaze_x/2;dy=gaze_y/2;
            break;
        default: return {};
    }
    // Leave a margin inside the rounded eye; never show a pupil on a blink.
    const int mx=std::max(0,(width-w)/2-6);
    const int my=std::max(0,(height-h)/2-6);
    return {true,(width-w)/2+std::clamp(dx,-mx,mx),
                 (height-h)/2+std::clamp(dy,-my,my),w,h};
}
} // namespace espen
