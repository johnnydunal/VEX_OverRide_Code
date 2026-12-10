#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/motors.h"

// GLOBAL VARS
const int MIN_HEIGHT = 0; // min lift height, in centidegrees (degrees * 100)
const int MAX_HEIGHT = 8000; // max lift height, in centidegrees (degrees * 100)
bool claw_opened = false;

void initialize()
{

    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors

    rotation_sensor.reset_position(); // reset rotation sensor on lift to 0
    rotation_sensor.set_reversed(true);
    
    /*
    pros::Task screenTask([&]() {
        while (true) {

            // print robot location to the brain screen
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // log position telemetry
            lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
            // delay to save resources
            pros::delay(50);
        }
    });
    */
    
}

void disabled()
{
    //
}

void competition_initialize() 
{
    //
}

void autonomous()
{
    //
}

void moveLiftToAngle(int target_centidegrees) {

    double kP = 0.05; // Depends based on lift weight and gear ratio
    int min_power = 20;

    while (true) {
        int error = target_centidegrees - rotation_sensor.get_position();

        // Exits when close to target
        if (std::abs(error) <= 150) {
            lift_one.brake();
            lift_two.brake();
            break;
        }

        int power = static_cast<int>(error * kP);

        // Enforce minimum power in the direction of travel so it doesn't stall
        if (power > 0) {
            power = std::clamp(power, min_power, 127);
        } else {
            power = std::clamp(power, -127, -min_power);
        }

        lift_one.move(power);
        lift_two.move(power);
        pros::delay(10);
    }
}

void moveSlightlyUp() {
    if (rotation_sensor.get_position() <= 2000) {
        moveLiftToAngle(300);
    }
}

void toggleClaw(){
    // toggle claw_open pneumatic
    claw_opened = !claw_opened;
    if (claw_opened) {
        claw_open.set_value(1);
    }
    else {
        claw_open.set_value(0);
        // move slightly up if at bottom
        moveSlightlyUp();
    }
}

void stackToCorrectHeight() {
    // this method moves lift down until stack is sensed, then stacks current pind
    while (true) {
        int dist_mm = distance_sensor.get(); // Returns 9999 if no object detected
        int confidence = distance_sensor.get_confidence();
        double velocity = distance_sensor.get_object_velocity();

        // pros::lcd::print(0, "Dist: %d mm (Conf: %d)", dist_mm, confidence);
        // pros::lcd::print(1, "Vel: %.2f m/s", velocity);

        // pros::lcd::print(0, "Distance: %d\n", distance_sensor.get());

        int32_t dist = distance_sensor.get();
        if (dist == PROS_ERR) {
        pros::lcd::print(0, "Sensor Error! errno: %d", errno);
        } else {
        pros::lcd::print(0, "Dist: %d mm", dist);
        }

        pros::delay(20);
    }
}

void opcontrol()
{

    // for specifying motor directions more clearly
    enum class motor_direction {
        reversed = -1,
        off = 0,
        forward = 1
    };

    bool drive_reversed = true; // keeps track of whether the drive is reversed or not
    motor_direction intake_direction = motor_direction::off;
    bool claw_flipped = false;

    // LIFT STUFF
    lift_one.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    lift_two.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    claw_flip.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    int target_position = 0;
    bool manual = true;
    
    // loop to continuously update motors
    while (true) {

        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        int rightY = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

        // Toggle drive reversed
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
            drive_reversed = !drive_reversed;
            controller.rumble("."); // rumble - actual vibration on controller
        }
        
        // Toggle intake
        /*
        If already on, both buttons (R1 and R2) will turn it off.
        If off, R1 will turn it on forward, and R2 will turn it on reversed.
        */
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
            if (intake_direction == motor_direction::off) {
                intake_direction = motor_direction::forward;
            }
            else {
                intake_direction = motor_direction::off;
            }
        }
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
            if (intake_direction == motor_direction::off) {
                intake_direction = motor_direction::reversed;
            }
            else {
                intake_direction = motor_direction::off;
            }
        }

        // toggle claw_open pneumatic
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
            toggleClaw();
        }

        /* NOT USED FOR NOW
        // toggle claw_flip motor
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
            claw_flipped = !claw_flipped;
            if (claw_flipped) {
                claw_flip.move_relative(300, 100);
            }
            else {
                claw_flip.move_relative(-300, 100);
            }
        }
        */

        // Reverse only the forward/backward direction, not the turning direction
        if (drive_reversed) {
            leftY = -leftY;
        }

        // set voltages for intake motor based on current intake setting
        if (intake_direction == motor_direction::forward) {
            intake.move(127);
        }
        else if (intake_direction == motor_direction::reversed) {
            intake.move(-127);
        }
        else {
            intake.move(0);
        }

        // LIFT Code
        if(manual){

            int current_pos = rotation_sensor.get_position();

            if(abs(rightY) < 2){ // prevent stick drift from messing up lift
                rightY = 0;
            }

            // Lift soft-stops
            if (current_pos >= MAX_HEIGHT && rightY > 0) {
                rightY = 0;
            }
            else if (current_pos <= MIN_HEIGHT && rightY < 0) {
                rightY = 0;
            }

            // Apply final power to lift motors
            if (rightY == 0) {
                lift_one.brake();
                lift_two.brake();
            } else {
                lift_one.move(rightY);
                lift_two.move(rightY);
            }

            // prints current lift position to brain screen
            pros::lcd::print(1, "Lift Pos: %d ", current_pos);
        }

        // PID-Based Movement for the lift
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
            moveLiftToAngle(4000);
        }
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            moveLiftToAngle(550);
            toggleClaw();
        }
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
            stackToCorrectHeight();
        }

        chassis.arcade(leftY, rightX); // Set drivetrain movement
        pros::delay(20); // Delay to save resources
    }
}