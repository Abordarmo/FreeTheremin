#ifndef MISC_H
#define MISC_H

const int BEND_MIN = -8912;
const int BEND_MAX = 8911;
constexpr int BEND_RANGE = abs(BEND_MIN) + BEND_MAX;

const int MIDI_CC_MAX = 127;

enum Mapping { 
	MAPPING_LIN, 
	MAPPING_LOG, 
	MAPPING_EXP 
};

// apply a curve to a normalized value
float curve(float x, Mapping type) {
	switch (type) {
		case MAPPING_LIN: return x;
        case MAPPING_LOG: return sqrt(x);
        case MAPPING_EXP: return x * x;
        default: return x;
	}
}

int normToExpr(float n) {
	return n * MIDI_CC_MAX;
}

int normToBend(float n) {
	return map(n * BEND_RANGE, 0, BEND_RANGE, BEND_MIN, BEND_MAX);
}

#endif // MISC_H
