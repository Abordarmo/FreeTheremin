#ifndef SENSOR_H
#define SENSOR_H

// VL53L0X wrapper for cleaner .ino
class Sensor {
private:
	// VL53L0X settings
	Adafruit_VL53L0X lox;
	byte xshut;
	
	// smoothing settings
	Smoothed<float> smooth;
	
	// distance settings
	float minMM;
	float maxMM;
	
	float dist;
	float norm;
	
public:
	// constructor
	Sensor(byte xshut, float minMM = 30, float maxMM = 300)
	: xshut(xshut), 
	  minMM(minMM),
	  maxMM(maxMM),
	  dist(0.0),
	  norm(0.0) {}
	
	// destructor
	virtual ~Sensor() {}
	
	// init. sensor (and log errors, if any)
	bool begin(byte address) {
		// assuming that pinMode is done through setup
		
		// reboot sensor
		digitalWrite(xshut, HIGH);
		delay(10);
		
		// try initing. at default lox address
		if (!lox.begin(0x29, &Wire)) 
			return false;
		
		// change address
		lox.setAddress(address);
		
		// init. smoothing filter
		smooth.begin(SMOOTHED_EXPONENTIAL, 10);
		
		// only runs if everything is right
		return true;
	}
	
	// read sensor and smooth raw data
	float read() {
		// this holds measurement data
		VL53L0X_RangingMeasurementData_t measure;
		
		// pass-in 'true' for debugging
		lox.rangingTest(&measure, false);
		
		// if reading is valid, smooth it
		if (measure.RangeStatus == 0)
			smooth.add(measure.RangeMilliMeter);
			
		dist = smooth.get();
		return dist;
	}
	
	// useful for distance to MIDI notes, bend, CC, etc.
	float normalize() {
		// avoid division by zero
		if (minMM == maxMM) return 0.0;
		
		// map() doesn't work w/ floats! we'll do it manually
		norm = (dist - minMM) / (maxMM - minMM);
		norm = constrain(norm, 0.0, 1.0);
		
		return norm;
	}
};

#endif // SENSOR_H
