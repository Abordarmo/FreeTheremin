#include <Adafruit_TinyUSB.h>
#include <Adafruit_VL53L0X.h>

#include <Wire.h>
#include <MIDI.h>
#include <Smoothed.h>

#include "misc.h"
#include "sensor.h"

// MIDI stuff 
Adafruit_USBD_MIDI usb_midi;
MIDI_CREATE_DEFAULT_INSTANCE(Adafruit_USBD_MIDI, usb_midi, MIDI);

// pitch / bend sensor
#define LOX1_XSHUT 16
#define LOX1_ADDR 0x30
Sensor s1(LOX1_XSHUT, 30, 300);

// expression / CC sensor
#define LOX2_XSHUT 17
#define LOX2_ADDR 0x31
Sensor s2(LOX2_XSHUT, 30, 300);

// MIDI note settings
bool noteActive = false;    // not playing by default
byte noteSemitone = 60;     // C4 by default
byte noteChannel = 2;       // channel 2 by default 
byte noteCC = 7;            // volume by default

const int noteThreshold = 0.05; 

void setup() {
	MIDI.begin(MIDI_CHANNEL_OMNI);
	
    Wire.begin();
    
    pinMode(LOX1_XSHUT, OUTPUT);
    pinMode(LOX2_XSHUT, OUTPUT);
    
    digitalWrite(LOX1_XSHUT, LOW);
    digitalWrite(LOX2_XSHUT, LOW);
    delay(20);
    
    // init. both sensors and stop execution if anything goes wrong
    if (!s1.begin(LOX1_ADDR)) while (1);
    if (!s2.begin(LOX2_ADDR)) while (1);
}

void loop() {
	s1.read();
	s2.read();
	
	float norm1 = s1.normalize();
	float norm2 = s2.normalize();

	// if sensor 2 is controlling volume, change behaviour
	if (noteCC == 7) {
		norm2 = 1.0 - norm2;
		norm2 = curve(norm2, MAPPING_LOG); // see misc.h for curve()
	}
	
	// convert normalized values to MIDI bend and CC
	int bendValue = normToBend(norm1);
	int exprValue = normToExpr(norm2);
		
	// add portamento to pitch / bend
	bendValue = s1Glide.add(bendValue);
	
	bool norm2AboveThresh = norm2 > noteThreshold;
	
	// if norm2 is above threshold, send MIDI data
	if (norm2AboveThresh) {
		MIDI.sendPitchBend(bendValue, noteChannel);
		MIDI.sendControlChange(noteCC, exprValue, noteChannel);
		
		// send noteOn if not playing yet
		if (!noteActive) {
			MIDI.sendNoteOn(noteSemitone, 127, noteChannel);
			noteActive = true;
		}
	} 
	
	// if norm2 is below threshold, turn note off
	if (!norm2AboveThresh) {
		MIDI.sendNoteOff(noteSemitone, 0, noteChannel);
		noteActive = false;
	}
	
	delay(5);
}
