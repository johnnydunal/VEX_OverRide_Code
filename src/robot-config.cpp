#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "lemlib/chassis/trackingWheel.hpp"
#include "pros/abstract_motor.hpp"

// PORT NUMBERS
const int LEFT_MOTOR_1_PORT = -1;
const int LEFT_MOTOR_2_PORT = -2;
const int RIGHT_MOTOR_1_PORT = 11;
const int RIGHT_MOTOR_2_PORT = 12;
const int INTAKE_PORT = 5;
const int LIFT_ONE_PORT = -7;
const int LIFT_TWO_PORT = 6;
const int CLAW_FLIP_PORT = 10;
const int ROTATION_SENSOR_PORT = 20;
const int DISTANCE_SENSOR_PORT = 16;

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::MotorGroup leftMotors({LEFT_MOTOR_1_PORT, LEFT_MOTOR_2_PORT}, pros::MotorGearset::blue);
pros::MotorGroup rightMotors({RIGHT_MOTOR_1_PORT, RIGHT_MOTOR_2_PORT}, pros::MotorGearset::blue);

pros::Motor intake (INTAKE_PORT, pros::MotorGearset::blue);

pros::Motor lift_one (LIFT_ONE_PORT, pros::MotorGearset::red);
pros::Motor lift_two (LIFT_TWO_PORT, pros::MotorGearset::red);

pros::Motor claw_flip(CLAW_FLIP_PORT, pros::MotorGearset::green); // motor to flip the claw

// sensors
pros::Rotation rotation_sensor(ROTATION_SENSOR_PORT);
pros::Distance distance_sensor(DISTANCE_SENSOR_PORT);

// pneumatics
pros::ADIDigitalOut claw_open('A'); // pneumatic to open the claw

lemlib::Drivetrain drivetrain(&leftMotors, // left motor group
                              &rightMotors, // right motor group
                              13, // 13 inch track width
                              lemlib::Omniwheel::OLD_325,
                              360, // drivetrain rpm is 360
                              0 // horizontal drift is 0
);

// lateral motion controller
lemlib::ControllerSettings linearController(10, // proportional gain (kP)
                                            0, // integral gain (kI)
                                            3, // derivative gain (kD)
                                            3, // anti windup
                                            1, // small error range, in inches
                                            100, // small error range timeout, in milliseconds
                                            3, // large error range, in inches
                                            500, // large error range timeout, in milliseconds
                                            0 // maximum acceleration (slew)
);

// angular motion controller
lemlib::ControllerSettings angularController(2, // proportional gain (kP)
                                             0, // integral gain (kI)
                                             10, // derivative gain (kD)
                                             3, // anti windup
                                             1, // small error range, in degrees
                                             100, // small error range timeout, in milliseconds
                                             3, // large error range, in degrees
                                             500, // large error range timeout, in milliseconds
                                             0 // maximum acceleration (slew)
);

// sensors for odometry
lemlib::OdomSensors sensors(nullptr, nullptr, nullptr, nullptr, nullptr);

// input curve for throttle input during driver control
lemlib::ExpoDriveCurve throttleCurve(3, // joystick deadband out of 127
                                     10, // minimum output where drivetrain will move out of 127
                                     1.019 // expo curve gain
);

// input curve for steer input during driver control
lemlib::ExpoDriveCurve steerCurve(3, // joystick deadband out of 127
                                  10, // minimum output where drivetrain will move out of 127
                                  1.019 // expo curve gain
);

// create the chassis
lemlib::Chassis chassis(drivetrain, linearController, angularController, sensors, &throttleCurve, &steerCurve);