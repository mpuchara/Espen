# Ala — Hero-inspired eye motion (experimental)
Base: Ala 0.2.28 / PR #56. Visual-only P4 change; no changes to audio,
Xiaozhi, drivers, existing mood policy or phone/watch apps.
- Independently positioned dark pupils inside the current colored eyes.
- Inward focus and smaller pupils while listening; gentle orbit.
- Smooth glances in idle, looking up while thinking, more active neutral
  speech, and response to the existing touch gaze.
- Existing emotional shapes, blinking, heart/star eyes, manual emotion
  priority, sleep and standby are preserved. Pupils disappear on short
  eyelids. No camera tracking or actual eye contact is claimed.
- Existing 50 ms LVGL tick and two reusable passive child objects.
- Host geometry test is wired into the build. CI and physical display
  checks are required before publication. Test story HUD, visual panels,
  rotated eyes, touch, sleep, and all 16 moods; compare frame timing.
Inspiration: https://github.com/vikramsinghvirdi/Hero-ESP32/blob/main/main/boards/hero-xiao-esp32s3-sense/hero_eye_display.cc
No Hero source copied; the integer motion is implemented for Ala.
