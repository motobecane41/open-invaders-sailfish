#pragma once
#include "arcade.h"
#include <SDL.h>
#include <algorithm>
#include <cmath>
namespace mobile {
struct Button { float x,y,r; int symbol; };
struct Pad {
    bool portrait=false;
    SDL_Texture *labels=nullptr;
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
        static const float scale=arcade_option("ARCADE_TARGET",135,100,175)/100.f;
        int closest=-1;
        float best=0;
        for(int i=0;i<count;i++) {
            auto b=buttons[i];
            float distance=std::hypot((x-b.x)*2.f,y-b.y);
            if(distance>b.r*scale || (closest>=0 && distance>=best)) continue;
            closest=i;
            best=distance;
        }
        if(closest>=0)
            for(auto &f:held) if(!f.button){ f={t.fingerId,closest+1}; return; }
    }
    void draw(SDL_Renderer *r,SDL_Texture *frame,int w,int h,const Button *buttons,int count,const char *path) {
        int pw,ph; SDL_GetRendererOutputSize(r,&pw,&ph);
        portrait=ph>pw;
        int W=std::max(pw,ph),H=std::min(pw,ph);
        float s=std::min(float(W)/w,float(H)/h);
        int a=int(w*s),b=int(h*s);
        SDL_Rect dst={(pw-a)/2,(ph-b)/2,a,b};
        SDL_SetRenderDrawColor(r,5,8,21,255); SDL_RenderClear(r);
        SDL_RenderCopyEx(r,frame,nullptr,&dst,portrait?90:0,nullptr,SDL_FLIP_NONE);
        if(!labels && count) {
            SDL_Surface *bmp=SDL_LoadBMP(path);
            if(bmp) {
                SDL_SetColorKey(bmp,1,SDL_MapRGB(bmp->format,0,0,0));
                labels=SDL_CreateTextureFromSurface(r,bmp); SDL_FreeSurface(bmp);
            }
        }
        SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
        for(int i=0;i<count;i++) {
            auto k=buttons[i];
            int x=portrait?(1-k.y)*H:k.x*W, y=portrait?k.x*W:k.y*H, radius=k.r*H;
            SDL_SetRenderDrawColor(r,120,204,255,down(i)?200:75);
            for(int j=-radius;j<=radius;j++) {
                int dx=int(sqrt(radius*radius-j*j));
                SDL_RenderDrawLine(r,x-dx,y+j,x+dx,y+j);
            }
            SDL_Rect src={96*k.symbol,0,96,96}, out={x-radius,y-radius,2*radius,2*radius};
            if(labels) SDL_RenderCopyEx(r,labels,&src,&out,portrait?90:0,nullptr,SDL_FLIP_NONE);
        }
        SDL_RenderPresent(r);
    }
};
}
