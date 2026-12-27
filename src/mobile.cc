#include "mobile.hpp"
#include <allegro.h>
#include "config.h"
extern bool title_screen_active, program_active, game_active;
extern int keysdefined[7], frames_missed;
extern "C" void mobile_audio(void);
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static mobile::Pad pad;
static char *home;
const char *mobile_home(){return home;}

void mobile_init()
{
    home=SDL_GetPrefPath("org.openinvaders","open-invaders");
    if(!home || SDL_InitSubSystem(SDL_INIT_VIDEO)) abort();
    window=SDL_CreateWindow("Open Invaders",0,0,800,600,SDL_WINDOW_FULLSCREEN_DESKTOP);
    renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!renderer) renderer=SDL_CreateRenderer(window,-1,0);
    texture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGB565,SDL_TEXTUREACCESS_STREAMING,800,600);
    screen=create_bitmap(800,600);
    if(!window || !renderer || !texture || !screen) {
        SDL_Log("Video initialization failed: %s",SDL_GetError()); exit(1);
    }
    clear_bitmap(screen);
}
void mobile_frame()
{
    pad.resize(renderer);
    static const mobile::Button buttons[]={
        {.085f,.81f,.09f,ARC_LEFT},{.915f,.81f,.09f,ARC_RIGHT},
        {.085f,.34f,.067f,ARC_BACK},{.915f,.10f,.048f,ARC_PAUSE}};
    static const mobile::Button menu[]={
        {.085f,.83f,.08f,ARC_LEFT},{.915f,.83f,.08f,ARC_RIGHT},
        {.085f,.32f,.073f,ARC_UP},{.085f,.56f,.073f,ARC_DOWN},{.915f,.42f,.10f,ARC_OK}};
    const auto *controls=title_screen_active?menu:buttons;
    int count=title_screen_active?5:4;
    static bool active=true;
    SDL_Event e;
    do {
        while(SDL_PollEvent(&e)) {
            if(e.type==SDL_QUIT) {
                program_active=game_active=title_screen_active=false; return;
            }
            if(e.type==SDL_WINDOWEVENT) {
                if(e.window.event==SDL_WINDOWEVENT_FOCUS_LOST) active=false;
                if(e.window.event==SDL_WINDOWEVENT_FOCUS_GAINED) active=true;
            }
            pad.event(e,controls,count);
            if(e.type==SDL_MOUSEBUTTONDOWN || e.type==SDL_MOUSEBUTTONUP) {
                if(e.button.which==SDL_TOUCH_MOUSEID) continue;
                int w,h; SDL_GetWindowSize(window,&w,&h);
                SDL_Event m={}; m.type=e.type==SDL_MOUSEBUTTONDOWN?SDL_FINGERDOWN:SDL_FINGERUP;
                m.tfinger.x=float(e.button.x)/w; m.tfinger.y=float(e.button.y)/h;
                pad.event(m,controls,count);
            }
        }
        if(!active) {SDL_Delay(50); frames_missed=0;}
    } while(!active);
    auto keys=SDL_GetKeyboardState(nullptr);
    for(int i=0;i<KEY_MAX;i++) key[i]=0;
    key[keysdefined[0]]=pad.down(0)||keys[SDL_SCANCODE_LEFT];
    key[keysdefined[1]]=pad.down(1)||keys[SDL_SCANCODE_RIGHT];
    key[keysdefined[2]]=(title_screen_active&&pad.down(2))||keys[SDL_SCANCODE_UP];
    key[keysdefined[3]]=(title_screen_active&&pad.down(3))||keys[SDL_SCANCODE_DOWN];
    key[KEY_ENTER]=keys[SDL_SCANCODE_RETURN]||(title_screen_active&&pad.down(4));
    key[keysdefined[4]]=keys[SDL_SCANCODE_SPACE]||key[KEY_ENTER];
    key[keysdefined[5]]=keys[SDL_SCANCODE_P]||(!title_screen_active&&pad.down(3));
    key[keysdefined[6]]=keys[SDL_SCANCODE_ESCAPE]||(!title_screen_active&&pad.down(2));
    mobile_audio();
    SDL_UpdateTexture(texture,nullptr,screen->line[0],screen->line[1]-screen->line[0]);
    pad.draw(renderer,texture,800,600,controls,count);
    SDL_Delay(1);
}
void mobile_close()
{
    destroy_bitmap(screen); screen=nullptr;
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_free(home);
    remove_sound(); SDL_Quit();
}
