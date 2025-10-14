#include <iostream>

#include <cstdlib>
#include <ctime>

#include "SensorDataProcessor.h"

using namespace std;

int main() {
	srand(static_cast<unsigned int>(time(0)));
	SensorDataProcessor sensor_a, sensor_b, sensor_c;

	for (int i = 0; i < 20; ++i) {

		int random_int = rand();
		float normalized_float = static_cast<float>(random_int) / static_cast<float>(RAND_MAX);

		float noise_value = (normalized_float - 0.5f) * 1.0f;
		float total_accel = 0.0f;
		int valid_sensor_count = 0;
		sensor_a.addReading(9.81f + noise_value);
		sensor_b.addReading(9.81f + noise_value);
		if (i == 10) {
			sensor_c.addReading(100.0f);
		}
		else {
			sensor_c.addReading(9.81f + noise_value);
		}

		if (!sensor_a.isFailed()) {
			total_accel += sensor_a.getFilteredAccel();
			valid_sensor_count++;
		}

		if (!sensor_b.isFailed()) {
			total_accel += sensor_b.getFilteredAccel();
			valid_sensor_count++;
		}

		if (!sensor_c.isFailed()) {
			total_accel += sensor_c.getFilteredAccel();
			valid_sensor_count++;
		}

		if (valid_sensor_count > 0) {
			float system_fused_accel = total_accel / valid_sensor_count;
			printf("Fused Acceleration: %.2f m/s²\n", system_fused_accel);
		}
		else {
			std:: cout << "SYSTEM FAILURE";
		}
	}
	return 0;
}