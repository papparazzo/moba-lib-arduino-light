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

#pragma once

#include "Arduino.h"
#include "moba-light-interface.h"

class LightCollection {
    public:
        struct LightGroup {
            InterfaceLight** items;
            uint8_t count;
        };

        LightCollection(LightGroup* groups, uint8_t count);

        void setup();
        void handle(char* data);

    private:
        void switchSinglePorts(char* payload, bool on);
        void switchGroup(uint8_t targetId, bool on);
        void switchGroups(char *payload, bool on);
        void parseMessage(char* data);

        void sleep();
        void wake();
        void test();

        uint8_t groupCount;
        LightGroup* groups;

        class TestMode {
            public:
                TestMode(LightCollection* lc) : lc{lc} {
                    testGroupIdx = lc->groupCount - 1;
                    testItemIdx = lc->groups[testGroupIdx].count - 1;
                }

                bool next() {

                    if (lc->groups[testGroupIdx].count > 0) {
                        lc->groups[testGroupIdx].items[testItemIdx]->off();
                    }

                    if (!firstRun && testItemIdx == lc->groups[testGroupIdx].count - 1 && testGroupIdx == lc->groupCount - 1) {
                        firstRun = true;
                        return true;
                    }

                    testItemIdx++;
                    if (testItemIdx >= lc->groups[testGroupIdx].count) {
                        testItemIdx = 0;
                        testGroupIdx = (testGroupIdx + 1) % lc->groupCount;
                    }

                    lc->groups[testGroupIdx].items[testItemIdx]->on();
                    firstRun = false;
                    return false;
                }
            private:
                LightCollection* lc;
                uint8_t testGroupIdx = 0;
                uint8_t testItemIdx = 0;
                bool firstRun = true;
        };

        TestMode testMode{this};
};
