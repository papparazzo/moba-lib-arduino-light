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

#include "moba-light-collection.h"
#include <string>
#include "Arduino.h"

LightCollection::LightCollection(LightGroup* groups, uint8_t count): groupCount{count}, groups{groups} {
}

void LightCollection::setup() {
    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->setup();
        }
    }
}

void LightCollection::handle(char* data) {
    parseMessage(data);

    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->handle();
        }
    }
}

/**
  <X[0|1]:...> Erstes Zeichen: Command, zweites Zeichen: 0 -> aus, 1 -> an, dritte Zeichen: ':'
  A -> Schalten einer Gruppe mit Animation <A1:46+48+50>
  G -> Schalten mehrer Ausgänge an und aus <G0:46+48+50>
  S -> Schalten eines Ausgangs <S1:1> TODO Hier noch Lichtarten (B, F, H, N, X) mit Parametern
  T -> Testen <T1> an, <T0> aus
  E -> Ökomodus <E1> an, <E0> aus
*/
void LightCollection::parseMessage(char* data) {
    if (data == nullptr) {
        return;
    }

    size_t len = strlen(data);
    if (len < 2) {
        return;
    }

    if (data[1] != '0' && data[1] != '1') {
        return;
    }
    const bool on = data[1] == '1';

    if (data[0] == 'E') {
        if (on) {
            sleep();
        } else {
            wake();
        }
        return;
    }

    if (data[0] == 'T') {
        test();
        return;
    }

    if (len < 4 || data[2] != ':') {
        return;
    }

    char* payload = data + 3;

    switch (data[0]) {
    case 'A':
        switchGroups(payload, on);
        break;

    case 'G':
        switchSinglePorts(payload, on);
        break;

    //case 'S': Implement

    default:
        break;
    }
}

void LightCollection::switchGroups(char* payload, bool on) {
    char *savePtr = nullptr;

    for (
        const char *tok = strtok_r(payload, "+", &savePtr);
        tok != nullptr;
        tok = strtok_r(nullptr, "+", &savePtr)
    ) {
        const uint8_t targetId = atoi(tok);
        switchGroup(targetId, on);
    }
}

void LightCollection::switchGroup(uint8_t targetId, bool on) {
    if (targetId >= groupCount) {
        return;
    }

    for (uint8_t i = 0; i < groups[targetId].count; i++) {
        if (on) {
            groups[targetId].items[i]->on();
        } else {
            groups[targetId].items[i]->off();
        }
    }
}

void LightCollection::sleep() {
    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->sleep();
        }
    }
}

void LightCollection::wake() {
    for (uint8_t i = 0; i < groupCount; i++) {
        for (uint8_t j = 0; j < groups[i].count; j++) {
            groups[i].items[j]->wake();
        }
    }
}

void LightCollection::switchSinglePorts(char* payload, bool on) {
    char *savePtr = nullptr;

    for (
        const char *tok = strtok_r(payload, "+", &savePtr);
        tok != nullptr;
        tok = strtok_r(nullptr, "+", &savePtr)
    ) {
        const uint8_t pin = atoi(tok);

        if (pin < 0 || pin >= 70) {
            continue;
        }

        pinMode(pin, OUTPUT);

        if (on) {
            digitalWrite(pin, INVERT_VAL_LOG(HIGH));
        } else {
            digitalWrite(pin, INVERT_VAL_LOG(LOW));
        }
    }
}

void LightCollection::test() {
    //this->testMode.next();
}