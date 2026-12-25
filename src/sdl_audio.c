#include <SDL.h>
#include "allegro.h"
#include "allegro/internal/aintern.h"

static SDL_AudioDeviceID device;
extern DIGI_DRIVER digi_mobile;
static int detect_audio(int input) {return !input;}
static int buffer_size(void) {return 512;}

static int start_audio(int input, int voices)
{
    SDL_AudioSpec want={0};
    want.freq=44100; want.channels=2; want.format=AUDIO_S16SYS; want.samples=512;
    if(input || SDL_InitSubSystem(SDL_INIT_AUDIO)) return -1;
    device=SDL_OpenAudioDevice(NULL,0,&want,NULL,0);
    if(!device) return -1;
    digi_mobile.voices=voices;
    _sound_bits=16; _sound_freq=44100; _sound_stereo=1;
    if(_mixer_init(1024,44100,1,1,&digi_mobile.voices)) {
        SDL_CloseAudioDevice(device); device=0; return -1;
    }
    SDL_PauseAudioDevice(device,0);
    return 0;
}
static void stop_audio(int input)
{
    if(!input && device) {
        SDL_CloseAudioDevice(device); device=0;
        _mixer_exit();
    }
}
// Keep the mixer on the same thread as DUMB and play_sample.
void mobile_audio(void)
{
    short samples[1024];
    if(!device) return;
    for(int i=0;i<5 && SDL_GetQueuedAudioSize(device)<8192;i++){
        _mix_some_samples((uintptr_t)samples,0,1);
        if(SDL_QueueAudio(device,samples,sizeof samples)) break;
    }
}

DIGI_DRIVER digi_mobile = {
    AL_ID('S','D','L','2'), "SDL2","SDL2","SDL2",
    0,0,MIXER_MAX_SFX,MIXER_DEF_SFX,
    detect_audio,start_audio,stop_audio,NULL,NULL,NULL,NULL,buffer_size,
   _mixer_init_voice,
   _mixer_release_voice,
   _mixer_start_voice,
   _mixer_stop_voice,
   _mixer_loop_voice,

   _mixer_get_position,
   _mixer_set_position,

   _mixer_get_volume,
   _mixer_set_volume,
   _mixer_ramp_volume,
   _mixer_stop_volume_ramp,

   _mixer_get_frequency,
   _mixer_set_frequency,
   _mixer_sweep_frequency,
   _mixer_stop_frequency_sweep,

   _mixer_get_pan,
   _mixer_set_pan,
   _mixer_sweep_pan,
   _mixer_stop_pan_sweep,

   _mixer_set_echo,
   _mixer_set_tremolo,
   _mixer_set_vibrato,
};
#include "allegro/platform/aintunix.h"
extern TIMER_DRIVER timerdrv_unix_pthreads;
static _DRIVER_INFO *mobile_timers(void)
{
    static _DRIVER_INFO list[]={{1,&timerdrv_unix_pthreads,1},{0,NULL,0}};
    return list;
}
void setup_unix(void)
{
    system_driver->timer_drivers=mobile_timers;
    system_driver->create_mutex=_unix_create_mutex;
    system_driver->destroy_mutex=_unix_destroy_mutex;
    system_driver->lock_mutex=_unix_lock_mutex;
    system_driver->unlock_mutex=_unix_unlock_mutex;
}
