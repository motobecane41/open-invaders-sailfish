#pragma once
#include "arcade_sdl.h"
#include <SDL.h>
#include <algorithm>
#include <cmath>
namespace mobile {
struct Button { float x,y,r; int symbol; };
struct Pad {
    bool portrait=false;
    int width=800,height=600;
    void resize(SDL_Renderer *renderer) {
        SDL_GetRendererOutputSize(renderer,&width,&height);
        portrait=height>width;
        if(portrait) std::swap(width,height);
    }
    Button place(Button b) const {
        b.r*=arcade_size()/100.f;
        float margin=(b.r+.02f)*height/width;
        b.x=std::max(margin,std::min(1-margin,b.x));
        if(b.symbol==ARC_PAUSE) {
            auto c=arcade_close(width,height);
            b.x=1.f-float(c.x)/width;
            b.y=float(c.y)/height;
            b.r=float(c.r)/height;
        }
        return b;
    }
    struct Contact { SDL_FingerID id; int button; } held[10]{};
    bool down(int index) const {
        for(auto f:held) if(f.button==index+1) return true;
        return false;
    }
    void reset(){ for(auto &f:held) f.button=0; }
    void event(const SDL_Event &e,const Button *buttons,int count) {
        if(e.type==SDL_WINDOWEVENT && e.window.event==SDL_WINDOWEVENT_FOCUS_LOST) reset();
        if(e.type!=SDL_FINGERDOWN && e.type!=SDL_FINGERUP && e.type!=SDL_FINGERMOTION) return;
        auto t=e.tfinger;
        for(auto &f:held) if(f.id==t.fingerId) f.button=0;
        if(e.type==SDL_FINGERUP) return;
        float x=portrait?t.y:t.x, y=portrait?1-t.x:t.y;
        if(arcade_close_hit(width,height,x*width,y*height)) {
            if(e.type==SDL_FINGERDOWN) arcade_request_exit();
            return;
        }
        static const float scale=arcade_option("ARCADE_TARGET",135,100,175)/100.f;
        int closest=-1;
        float best=0;
        for(int i=0;i<count;i++) {
            auto b=place(buttons[i]);
            float distance=std::hypot((x-b.x)*width/height,y-b.y);
            if(distance>b.r*scale || (closest>=0 && distance>=best)) continue;
            closest=i;
            best=distance;
        }
        if(closest>=0)
            for(auto &f:held) if(!f.button){ f={t.fingerId,closest+1}; return; }
    }
    void draw(SDL_Renderer *r,SDL_Texture *frame,int w,int h,const Button *buttons,int count) {
        int pw,ph; SDL_GetRendererOutputSize(r,&pw,&ph);
        portrait=ph>pw;
        int W=std::max(pw,ph),H=std::min(pw,ph);
        float s=std::min(float(W)/w,float(H)/h);
        int a=int(w*s),b=int(h*s);
        SDL_Rect dst={(pw-a)/2,(ph-b)/2,a,b};
        SDL_SetRenderDrawColor(r,5,8,21,255); SDL_RenderClear(r);
        SDL_RenderCopyEx(r,frame,nullptr,&dst,portrait?90:0,nullptr,SDL_FLIP_NONE);
        SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
        for(int i=0;i<count;i++) {
            auto k=place(buttons[i]);
            int x=portrait?(1-k.y)*H:k.x*W, y=portrait?k.x*W:k.y*H;
            arcade_draw_key(r,x,y,k.r*H,k.symbol,down(i),portrait?1:0);
        }
        arcade_draw_close(r,W,H,portrait?1:0);
        SDL_RenderPresent(r);
    }
};
}
