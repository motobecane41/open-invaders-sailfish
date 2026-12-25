#define PACKAGE_DATA_DIR "/usr/share"
#define PACKAGE "open-invaders"
#define VERSION "0.3"
#undef SCREEN_W
#undef SCREEN_H
#define SCREEN_W 800
#define SCREEN_H 600
#define is_windowed_mode() 0
void mobile_init();
void mobile_frame();
void mobile_close();
const char *mobile_home();
