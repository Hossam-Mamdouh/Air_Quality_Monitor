#pragma once

void gasSensor_init();
int gasSensor_readRaw();
bool gasSensor_isSmokeDetected(int reading);
