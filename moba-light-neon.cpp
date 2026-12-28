/*
 *  Project:    moba-lib-arduino-light
 *
 *  Copyright (C) 2022 Stefan Paproth <pappi-@gmx.de>
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Affero General Public License as
 *  published by the Free Software Foundation, either version 3 of the
 *  License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU Affero General Public License for more details.
 *
 *  You should have received a copy of the GNU Affero General Public License
 *  along with this program. If not, see <http://www.gnu.org/licenses/agpl.txt>.
 *
 */

#include "moba-light-neon.h"
#include "Arduino.h"

NeonLight::NeonLight(uint8_t pin, uint32_t startMin, uint32_t startMax) :
BulbLight{pin}, startMin {startMin}, startMax{startMax} {

}

void NeonLight::on() {
    if(state != State::OFF) {
        return;
    }
    prevTimestamp = millis();
    prevTimestampEffect = millis();
    interval = 0;
    startupDuration = random(startMin, startMax); // Startdauer des Zündvorgangs
    ledIsOn = false;
    digitalWrite(pin, INVERT_VAL_LOG(LOW));
    state = State::STARTING;
}

void NeonLight::off() {
    state = State::OFF;
    BulbLight::off();
}

void NeonLight::handle() {
    if(state == State::OFF || state == State::RUNNING || isSleeping) {
        return;
    }

    auto currentTimestamp = millis();

    flicker(currentTimestamp);

    if (currentTimestamp - prevTimestamp > startupDuration) {
        state = State::RUNNING;
        digitalWrite(pin, INVERT_VAL_LOG(HIGH));
    }
}

void NeonLight::flicker(unsigned long currentTimestamp) {
    if (currentTimestamp - prevTimestampEffect < interval) {
        return;
    }

    ledIsOn = !ledIsOn;                        // hart umschalten

    // Fortschritt des Zuendens: 0 % (gerade an) .. 100 % (fast stabil)
    uint32_t elapsed = currentTimestamp - prevTimestamp;
    if (elapsed > startupDuration) {
        elapsed = startupDuration;
    }
    uint32_t progress = (elapsed * 100) / startupDuration;   // 0..100

    if (ledIsOn) {
        digitalWrite(pin, INVERT_VAL_LOG(HIGH));   // Blitz: wird laenger
        interval = random(20 + (progress * 30) / 100,       //  20 -> 50
                          120 + (progress * 180) / 100);    // 120 -> 300
    } else {
        digitalWrite(pin, INVERT_VAL_LOG(LOW));    // Luecke: wird kuerzer
        interval = random(10 + (progress * 20) / 100,       //  10 -> 30  (untere Grenze)
                          400 - (progress * 370) / 100);    // 400 -> 30  (obere Grenze)
    }
    prevTimestampEffect = currentTimestamp;
}