#ifndef _SDL_SOUND_H_
#define _SDL_SOUND_H_

#include "Services/Audio/AudioDriver.h"
#include "System/Process/Process.h"
#include <SDL2/SDL.h>

class SDLAudioDriver;

class SDLAudioDriverThread : public SysThread {
  public:
    SDLAudioDriverThread(SDLAudioDriver *driver);
    virtual ~SDLAudioDriverThread() {};
    virtual bool Execute();
    virtual void RequestTermination();
    void Notify();

  private:
    SDLAudioDriver *driver_;
    SysSemaphore *semaphore_;
};

class SDLAudioDriver : public AudioDriver {
  public:
    int GetUnderrunCount() const { return underruns_; }
    int GetQueuedCount() const {
        return (poolQueuePosition_ - poolPlayPosition_ + SOUND_BUFFER_COUNT) %
               SOUND_BUFFER_COUNT;
    }
    int GetTargetCount() const {
        return settings_.preBufferCount_ > 2 ? settings_.preBufferCount_ : 2;
    }
    SDLAudioDriver(AudioSettings &settings);
    virtual ~SDLAudioDriver();

    // Sound implementation
    virtual bool InitDriver();
    virtual void CloseDriver();
    virtual bool StartDriver();
    virtual void StopDriver();
    virtual int GetPlayedBufferPercentage();
    virtual int GetSampleRate();
    virtual bool Interlaced() { return true; };
    virtual double GetStreamTime();
    // Additional
    void OnChunkDone(Uint8 *stream, int len);

  private:
    volatile int underruns_ = 0;
    int fragSize_; // Actual fragsize used by the driver
    char *unalignedMain_;
    char *mainBuffer_;
    char *miniBlank_;
    int bufferPos_;
    int bufferSize_;
    int sampleRate_;
    SDLAudioDriverThread *thread_;
    Uint32 startTime_;
};

#endif
