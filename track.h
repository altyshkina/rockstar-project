#ifndef TRACK_H
#define TRACK_H

#include "globals.h"

inline void loadTrack()
{
    trackSize = track1Size;
    track = new Pick[trackSize];
    int count = 0;
    for (int i = 0; i < trackSize; i++) {
        track[i] = track1[i];
        if (track[i].type == KEY_FOUR) {
            count++;
            if (count % 2 == 0) {
                track[i].type = KEY_FIVE;
            }
        }
    }
}

inline void unloadTrack()
{
    delete[] track;
}

inline bool isValidStroke(unsigned int key, long long ms)
{
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type == key) {
            long long diff = abs(ms - track[i].timestamp);
            if (diff < reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                lastDiff = diff;
                return true;
            }
        }
    }
    return false;
}

inline void registerKeyPress(unsigned int key)
{
        if (isValidStroke(key, dtmsSince(startTime))) {
        switch (key) {
        case KEY_ONE:
            play(key1Sound);
            break;
        case KEY_TWO:
            play(key2Sound);
            break;
        case KEY_THREE:
            play(key3Sound);
            break;
        case KEY_FOUR:
            play(key4Sound);
            break;
        case KEY_FIVE:
            play(key4Sound);
            break;
        }
          if (lastDiff < perfectEpsilon) {
            score += 30;
        } else {
            score += 15;
        }
        combo++;
                if (combo > maxCombo) {
            maxCombo = combo;
        }
    } else {
        misses++;
        combo = 0;
      }    
}
    
inline void checkForLateKeys()
{
    const long long ms = dtmsSince(startTime);
    for (int i = 0; i < trackSize; i++) {
        if (track[i].type != KEY_NULL && ms > track[i].timestamp) {
            if (ms - track[i].timestamp > reactionEpsilon + forgivenessEpsilon) {
                track[i].type = KEY_NULL;
                track[i].type = KEY_NULL;
                misses++;
                lives--;
                combo = 0;
            }
        }
    }
}

#endif // TRACK_H
