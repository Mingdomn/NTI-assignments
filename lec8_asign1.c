#include <stdio.h>

typedef enum {
	OFF,
	ON
} DeviceState;

typedef union {
	float temperature;
	int error_code;
} SensorData;

typedef struct {
	int id;
	DeviceState state;
	SensorData data;
} Device;

typedef struct {
	unsigned char power:1;
	unsigned char wifi:1;
	unsigned char error:1;
	unsigned char reserved:5;
} HardwareRegister;

int main(void) {
	Device MySensor = { .id = 404, .state = ON, .data.temperature = 26.5 };
	HardwareRegister reg = { .power = 1, .wifi = 1, .error = 0 };

	printf("--- Device Info ---\n"
	    "Device ID: %d\nDevice State: %d\nTemperature: %f\n\n",
	    MySensor.id, MySensor.state, MySensor.data.temperature);

	printf("--- Hardware Register ---\n"
	    "Power: %d, WiFi: %d, Error: %d\nRegister Size: %zu bytes\n",
	    reg.power, reg.wifi, reg.error, sizeof(reg));
}
