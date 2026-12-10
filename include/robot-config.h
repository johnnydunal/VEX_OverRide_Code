#ifndef ROBOT_CONFIG_H
#define ROBOT_CONFIG_H

#include "api.h"
#include "lemlib/api.hpp" // IWYU pragma: keep

extern pros::Controller controller;

// motor groups/motors
extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;

extern pros::Motor intake;
extern pros::Motor lift_one;
extern pros::Motor lift_two;
extern pros::Motor claw_flip;

// sensors
extern pros::Rotation rotation_sensor;
extern pros::Distance distance_sensor;
// imu later

// pneumatics
extern pros::ADIDigitalOut claw_open;

// drivetrain
extern lemlib::Drivetrain drivetrain;

// lateral motion controller
extern lemlib::ControllerSettings linearController;

// angular motion controller
extern lemlib::ControllerSettings angularController;

// sensors for odometry
extern lemlib::OdomSensors sensors;

// input curve for throttle input during driver control
extern lemlib::ExpoDriveCurve throttleCurve;

// input curve for steer input during driver control
extern lemlib::ExpoDriveCurve steerCurve;

// create the chassis
extern lemlib::Chassis chassis;

#endif