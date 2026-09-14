#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/motors.h"

void initialize()
{

    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors
    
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

void opcontrol()
{

    enum class motor_direction {
        reversed = -1,
        off = 0,
        forward = 1
    };

    bool drive_reversed = false;
    motor_direction intake_direction = motor_direction::off;
    
    // loop to continuously update motors
    while (true) {

        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // Toggle drive reversed
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
            drive_reversed = !drive_reversed;
        }
        
        // Toggle intake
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

        if (drive_reversed) {
            leftY = -leftY;
        }

        if (intake_direction == motor_direction::forward) {
            intake.move(127);
        }
        else if (intake_direction == motor_direction::reversed) {
            intake.move(-127);
        }
        else {
            intake.move(0);
        }

        chassis.arcade(leftY, rightX);
        pros::delay(20); // delay to save resources
    }
}