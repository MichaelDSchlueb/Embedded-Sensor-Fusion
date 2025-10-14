// Define the filter depth and the failure threshold
constexpr size_t FILTER_DEPTH = 10;
// Represents the raw reading that indicates a hardware failure
constexpr float FAILURE_THRESHOLD_ACCEL = 100.0f;

class SensorDataProcessor {
private:
    float raw_data_buffer[FILTER_DEPTH];
    size_t head_index = 0;
    bool is_failed = false; // New state variable

public:
    // **TODO 1: Implement the method to add a new reading, checking for failure**
    void addReading(float new_accel) {
        if (new_accel > FAILURE_THRESHOLD_ACCEL) {
            is_failed = true; // Mark as failed if threshold exceeded
        }
        else {
            is_failed = false; // Reset failure state if valid reading
            raw_data_buffer[head_index] = new_accel;
            head_index = (head_index + 1) % FILTER_DEPTH;
        }
    };

    // **TODO 2: Implement the filter calculation**
    float getFilteredAccel() const {
        float sum = 0.0f;
        for (int i = 0; i < FILTER_DEPTH; ++i) {
            sum += raw_data_buffer[i];
        }
		return sum / (float)FILTER_DEPTH;
    }

    // **New Getter to check the sensor state**
    bool isFailed() const { return is_failed; }
};