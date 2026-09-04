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

    bool reversed = false;
    
    // loop to continuously update motors
    while (true) {

        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            reversed = !reversed;
        } 

        if (reversed) {
            leftY = -leftY;
            rightX = -rightX;
        }

        chassis.arcade(leftY, rightX);
        pros::delay(20);
    }
}