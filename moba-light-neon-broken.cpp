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

#include "moba-light-neon-broken.h"
#include "Arduino.h"

BrokenNeonLight::BrokenNeonLight(uint8_t pin, uint32_t startMin, uint32_t startMax): NeonLight{pin, startMin, startMax} {
}

void BrokenNeonLight::handle() {
    if(state == State::OFF || isSleeping) {
        return;
    }

    auto currentTimestamp = millis();

    if (state == State::RUNNING) {
        brokenFlicker(currentTimestamp);
        return;
    }

    flicker(currentTimestamp);

    if (currentTimestamp - prevTimestamp > startupDuration) {
        state = State::RUNNING;
        ledIsOn = true;
        inBurst = false;
        digitalWrite(pin, INVERT_VAL_LOG(HIGH));
        interval = random(2000, 8000);         // Ruhephase bis zur ersten Stoerung
        prevTimestampEffect = currentTimestamp;
    }
}


void BrokenNeonLight::brokenFlicker(unsigned long currentTimestamp) {
    if (currentTimestamp - prevTimestampEffect < interval) {
        return;
    }

    if (!inBurst) {
        // Ruhephase vorbei -> Stoer-Burst starten
        inBurst = true;
        burstEnd = currentTimestamp + random(100, 700);   // Dauer des Flackerns
        ledIsOn = false;
        digitalWrite(pin, INVERT_VAL_LOG(LOW));
        interval = random(20, 90);                        // schnelles Zucken
        prevTimestampEffect = currentTimestamp;
        return;
    }

    if (currentTimestamp >= burstEnd) {
        // Burst vorbei -> wieder stabil an, naechste Stoerung planen
        inBurst = false;
        ledIsOn = true;
        digitalWrite(pin, INVERT_VAL_LOG(HIGH));
        interval = random(2000, 8000);
        prevTimestampEffect = currentTimestamp;
        return;
    }

    // Burst laeuft -> hart weiterzucken
    ledIsOn = !ledIsOn;
    digitalWrite(pin, INVERT_VAL_LOG(ledIsOn ? HIGH : LOW));
    interval = random(20, 90);
    prevTimestampEffect = currentTimestamp;
}

