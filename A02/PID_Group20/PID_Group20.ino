#include <Encoder.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// 1. Pin definitions - Lab 7
#define ENCODER_A 2
#define ENCODER_B 3

#define MOTOR_CCW 11
#define MOTOR_CW 10
#define enA 9

Encoder myEnc(ENCODER_B, ENCODER_A);


// 2. System parameters
const float COUNTS_PER_REV = 440.0;
const float SUPPLY_VOLTAGE = 9.0;
const float MAX_VOLTAGE = 6.0;
const int MAX_PWM = 170; // Preserve the original nominal voltage limit
const int friction_pwm = 15; // Fixed experimental offset; PID only

const float MAX_TARGET_ANGLE = 15.0;
const float MAX_START_ANGLE = 45.0;
const float SAFETY_ANGLE = 60.0;

const unsigned long SAMPLE_US = 10000;
const unsigned long PRINT_MS = 40;
const float D_FILTER_ALPHA = 0.3;
const float I_DEADBAND_DEG = 0.5;
const unsigned long MAX_RUN_MS = 8000; // Backup stop; STOP remains available

// Change only after checking physical directions
const int ENCODER_SIGN = 1;
const int MOTOR_SIGN = 1;


// 3. PID parameters and variables
float Kp = 0;
float Ki = 0;
float Kd = 0;

float desired_angle = 0;
float angle_deg = 0;

float error = 0;
float previous_error = 0;
float integral = 0;
float derivative = 0;

float control_voltage = 0;
int motor_pwm_value = 0;

bool running = false;
bool zeroed = false;
bool configured = false;
bool first_sample = true;

unsigned long previous_time = 0;
unsigned long start_time = 0;
unsigned long last_print = 0;

char input_buffer[80];
byte input_length = 0;
bool input_overflow = false;


// 4. Encoder functions - Lab 7
float tick_to_deg(long tick)
{
    return tick * 360.0 / COUNTS_PER_REV;
}

float get_angle()
{
    long encoder_count = myEnc.read();

    return ENCODER_SIGN *
           tick_to_deg(encoder_count);
}


// 5. Motor functions - Lab 7
void forward()
{
    digitalWrite(MOTOR_CW, HIGH);
    digitalWrite(MOTOR_CCW, LOW);
}

void reverse()
{
    digitalWrite(MOTOR_CW, LOW);
    digitalWrite(MOTOR_CCW, HIGH);
}

void stop_motor()
{
    analogWrite(enA, 0);

    digitalWrite(MOTOR_CW, LOW);
    digitalWrite(MOTOR_CCW, LOW);

    motor_pwm_value = 0;
}

void activate_motor(float voltage)
{
    if (!isfinite(voltage))
    {
        stop_motor();
        return;
    }

    voltage = constrain(voltage, -MAX_VOLTAGE, MAX_VOLTAGE);
    int new_pwm = MOTOR_SIGN * round(255.0 * voltage / SUPPLY_VOLTAGE);
    // Add a modest friction offset only outside the target deadband.
    // Taper the offset near the target and do not boost braking commands.
    float error_deg = desired_angle - angle_deg;
    if (Ki > 0 && friction_pwm > 0 && new_pwm != 0 &&
        fabs(error_deg) > I_DEADBAND_DEG && voltage * error_deg > 0)
    {
        float scale = constrain((fabs(error_deg) - I_DEADBAND_DEG) / 2.0f, 0.0f, 1.0f);
        int boost = round(friction_pwm * scale);
        new_pwm += (new_pwm > 0 ? boost : -boost);
    }
    new_pwm = constrain(new_pwm, -MAX_PWM, MAX_PWM);

    if (new_pwm == 0)
    {
        stop_motor();
        return;
    }

    // Disable output only when starting or changing direction.
    if (motor_pwm_value == 0 ||
        (new_pwm > 0) != (motor_pwm_value > 0))
    {
        analogWrite(enA, 0);
        if (new_pwm > 0)
            forward();
        else
            reverse();
    }

    motor_pwm_value = new_pwm;
    analogWrite(enA, abs(motor_pwm_value));
}


// 6. PID controller
void reset_pid()
{
    error = 0;
    previous_error = 0;
    integral = 0;
    derivative = 0;
    control_voltage = 0;
    first_sample = true;
}

float calculate_pid(float dt)
{
    // Convert angle error from degrees to radians
    error = (desired_angle - angle_deg) * DEG_TO_RAD;

    // Proportional component
    float P = Kp * error;

    // Derivative component
    if (first_sample)
    {
        derivative = 0;
        first_sample = false;
    }
    else
    {
        float raw_derivative = (error - previous_error) / dt;
        // Low-pass filter to reduce encoder quantization noise.
        derivative = D_FILTER_ALPHA * raw_derivative +
                     (1.0 - D_FILTER_ALPHA) * derivative;
    }

    float D = Kd * derivative;

    // Integral component with Anti-Windup
    if (Ki > 0 && fabs(desired_angle - angle_deg) > I_DEADBAND_DEG)
    {
        float candidate = integral + error * dt;

        float candidate_output =
            P + Ki * candidate + D;

        float effective_output = candidate_output;
        if (friction_pwm > 0 && candidate_output * error > 0)
        {
            float scale = constrain((fabs(desired_angle - angle_deg) - I_DEADBAND_DEG) / 2.0f, 0.0f, 1.0f);
            float offset = round(friction_pwm * scale) * SUPPLY_VOLTAGE / 255.0f;
            effective_output += (candidate_output > 0 ? offset : -offset);
        }

        if ((effective_output >= -MAX_VOLTAGE &&
             effective_output <= MAX_VOLTAGE) ||
            (effective_output > MAX_VOLTAGE &&
             error < 0) ||
            (effective_output < -MAX_VOLTAGE &&
             error > 0))
        {
            integral = candidate;
        }
    }
    else if (Ki == 0)
    {
        integral = 0;
    }

    float I = Ki * integral;

    previous_error = error;

    // Total PID control signal
    return constrain(
        P + I + D,
        -MAX_VOLTAGE,
        MAX_VOLTAGE
    );
}


// 7. Safety and experiment control
void stop_experiment()
{
    running = false;

    stop_motor();
    reset_pid();
}

void zero_encoder()
{
    stop_experiment();

    myEnc.write(0);
    angle_deg = 0;
    zeroed = true;

    Serial.println("Encoder zeroed.");
}

void print_data();

void start_experiment()
{
    if (running)
    {
        Serial.println("Already running.");
        return;
    }

    if (!zeroed)
    {
        Serial.println("ERROR: Send ZERO first.");
        return;
    }

    if (!configured || Kp <= 0)
    {
        Serial.println("ERROR: Set PID parameters first.");
        return;
    }

    angle_deg = get_angle();

    if (abs(angle_deg) > MAX_START_ANGLE)
    {
        Serial.println("ERROR: Initial angle too large.");
        return;
    }

    reset_pid();

    Serial.print("Friction PWM = ");
    Serial.println(Ki > 0 ? friction_pwm : 0);
    Serial.println("Time,Desired,Angle,Error,PWM");
    Serial.flush(); // Finish header before starting control.
    start_time = millis();
    last_print = start_time;

    previous_time = micros();
    running = true;
    print_data(); // Record initial angle before motor activation.
}


// 8. Data collection
void print_data()
{
    float time_sec =
        (millis() - start_time) / 1000.0;

    Serial.print(time_sec, 3);
    Serial.print(",");

    Serial.print(desired_angle, 2);
    Serial.print(",");

    Serial.print(angle_deg, 2);
    Serial.print(",");

    Serial.print(desired_angle - angle_deg, 2);
    Serial.print(",");

    Serial.println(motor_pwm_value);
}


// 9. User interface
void print_menu()
{
    Serial.println("===== PID Controller v3.1 =====");
    Serial.println("Gains: voltage/radian convention");
    Serial.println("ZERO - Reset encoder");
    Serial.println("SET Kp Ki Kd Angle");
    Serial.println("START - Start experiment");
    Serial.println("STOP - Stop experiment");
    Serial.println("ANGLE - Read current angle");
    Serial.println("HELP - Show commands");
}

bool read_number(char* token, float &value)
{
    if (token == NULL)
        return false;

    char* end;
    value = strtod(token, &end);

    return end != token &&
           *end == '\0' &&
           isfinite(value);
}

void process_input(char* command)
{
    char* action = strtok(command, " ");

    if (action == NULL)
        return;

    if (strcmp(action, "STOP") == 0)
    {
        stop_experiment();
        Serial.println("Motor stopped.");
        return;
    }

    if (running)
    {
        Serial.println("Send STOP first.");
        return;
    }

    if (strcmp(action, "ZERO") == 0)
    {
        zero_encoder();
    }

    else if (strcmp(action, "SET") == 0)
    {
        float newKp, newKi, newKd, newAngle;

        bool valid =
            read_number(strtok(NULL, " "), newKp) &&
            read_number(strtok(NULL, " "), newKi) &&
            read_number(strtok(NULL, " "), newKd) &&
            read_number(strtok(NULL, " "), newAngle);

        if (!valid || strtok(NULL, " ") != NULL)
        {
            Serial.println("ERROR: Invalid parameters.");
            return;
        }

        if (newKp < 0 || newKi < 0 || newKd < 0 ||
            abs(newAngle) > MAX_TARGET_ANGLE)
        {
            Serial.println("ERROR: Parameters out of range.");
            return;
        }

        Kp = newKp;
        Ki = newKi;
        Kd = newKd;
        desired_angle = newAngle;

        configured = true;
        reset_pid();

        Serial.print("Kp = ");
        Serial.println(Kp, 6);

        Serial.print("Ki = ");
        Serial.println(Ki, 6);

        Serial.print("Kd = ");
        Serial.println(Kd, 6);

        Serial.print("Target = ");
        Serial.println(desired_angle, 2);
    }

    else if (strcmp(action, "START") == 0)
    {
        start_experiment();
    }

    else if (strcmp(action, "ANGLE") == 0)
    {
        Serial.print("Angle = ");
        Serial.println(get_angle(), 2);
    }

    else if (strcmp(action, "HELP") == 0)
    {
        print_menu();
    }

    else
    {
        Serial.println("Unknown command.");
    }
}

void get_user_input()
{
    // Non-blocking serial input
    while (Serial.available() > 0)
    {
        char ch = Serial.read();

        if (ch == '\n' || ch == '\r')
        {
            if (!input_overflow && input_length > 0)
            {
                input_buffer[input_length] = '\0';
                process_input(input_buffer);
            }

            input_length = 0;
            input_overflow = false;
        }
        else if (!input_overflow)
        {
            if (input_length < sizeof(input_buffer) - 1)
            {
                input_buffer[input_length++] = ch;
            }
            else
            {
                input_overflow = true;
                stop_experiment();
            }
        }
    }
}


// 10. Setup
void setup()
{
    digitalWrite(enA, LOW);
    pinMode(enA, OUTPUT);

    pinMode(MOTOR_CW, OUTPUT);
    pinMode(MOTOR_CCW, OUTPUT);

    stop_motor();

    Serial.begin(9600);

    print_menu();
}


// 11. Main loop
void loop()
{
    get_user_input();

    if (!running)
        return;

    if (millis() - start_time >= MAX_RUN_MS)
    {
        stop_experiment();
        Serial.println("SAFETY STOP: Time limit reached.");
        return;
    }

    // Read current pendulum position
    angle_deg = get_angle();

    // Safety angle limit
    if (abs(angle_deg) > SAFETY_ANGLE)
    {
        stop_experiment();
        Serial.println("SAFETY STOP: Angle limit exceeded.");
        return;
    }

    unsigned long current_time = micros();
    unsigned long elapsed =
        current_time - previous_time;

    // PID sampling interval
    if (elapsed >= SAMPLE_US)
    {
        float dt = elapsed / 1000000.0;
        previous_time = current_time;

        control_voltage = calculate_pid(dt);

        if (!isfinite(control_voltage))
        {
            stop_experiment();
            Serial.println("SAFETY STOP: Invalid control signal.");
            return;
        }

        activate_motor(control_voltage);
    }

    // Save experiment measurements
    if (millis() - last_print >= PRINT_MS &&
        Serial.availableForWrite() >= 40)
    {
        last_print = millis();
        print_data();
    }
}
