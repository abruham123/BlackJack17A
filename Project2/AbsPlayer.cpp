/* 
 * File:   AbsPlayer.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Abstract player implementation. Stores the shared name.
 */

#include "AbsPlayer.h"
#include <cstring>

AbsPlayer::AbsPlayer() {
    name[0] = '\0';
    displayName = "";
}

AbsPlayer::~AbsPlayer() {
}

void AbsPlayer::setName(const char nm[]) {
    strncpy(name, nm, 31);
    name[31] = '\0';
    displayName = string(name);
}
