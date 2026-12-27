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

#include "moba_light_collection.h"
#include "Arduino.h"

LightCollection::LightCollection(LightGroup* groups, uint8_t count) {
    groupCount = count;
    this->groups = groups;
}

void LightCollection::setup() {
    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->setup();
        }
    }
}

void LightCollection::handle() {
    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->handle();
        }
    }
}

void LightCollection::test() {
    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->setup();
        }
    }
}

void LightCollection::switchGroup(uint8_t targetId, bool on) {
    for (uint8_t i = 0; i < groups[targetId].count; i++) {
        if (on) {
            groups[targetId].items[i]->on();
        } else {
            groups[targetId].items[i]->off();
        }
    }
}




/*
void test(char* payload) {
    if (payload[0] == '\0') {
        return;
    }



    stopTestMode();

    char* savePtrPin;
    testPinCount = 0;

    for (
        char* pinToken = strtok_r(payload, ",", &savePtrPin);
        pinToken != nullptr;
        pinToken = strtok_r(nullptr, ",", &savePtrPin)
    ) {
        uint8_t temp = atoi(pinToken);
        if (temp >= 2 && temp <= 69) {
            testPins[testPinCount++] = temp;
        } else {
            Serial.println(F("INVALID_PIN_GIVEN"));
        }
    }

    if (testPinCount > 0) {
        currentTestMode = TESTMODE_GROUP;
        for (uint8_t i = 0; i < testPinCount; i++) {
            pinMode(testPins[i], OUTPUT);
            digitalWrite(testPins[i], INVERT ? LOW : HIGH);
        }
        Serial.print(F("TEST_GROUP_ON:"));
        Serial.println(testPinCount);
    }
}

void updateTestMode() {
    if (millis() - testTimestamp >= 1000) {
        digitalWrite(currentTestPin, INVERT ? HIGH : LOW);
        currentTestPin++;

        if (currentTestPin <= 69) {
            pinMode(currentTestPin, OUTPUT);
            digitalWrite(currentTestPin, INVERT ? LOW : HIGH);
            testTimestamp = millis();
            Serial.print(F("TEST_PIN:"));
            Serial.println(currentTestPin);
        } else {
            currentTestMode = TESTMODE_OFF;
            Serial.println(F("TEST_DONE"));
        }
    }
}
*/
