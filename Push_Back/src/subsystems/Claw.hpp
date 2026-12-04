#pragma once

#include "main.h"
#include "math/PID.hpp"
#include <adi.hpp>
#include <ports.hpp>
#include <architecture/AbstractSubsystem.hpp>

class Claw : public AbstractSubsystem
{
    friend class AbstractSystem;
public:
    enum ClawPos { //TODO: find actual values.
        DOWN = 0,
        LEVEL = 90,
        UP = 180
    };
    void periodic() override;

    void initialize() override;

    void toggle();

    void set_claw_pos(ClawPos new_pos);

    void disabled_periodic() override;

    void shutdown() override;
private:
    pros::adi::DigitalOut claw_piston = pros::adi::DigitalOut(Ports::LIFT_PISTON_PORT);
    pros::Motor claw_motor = pros::Motor(1/*Fill With Proper Port When Ready.*/);

    ClawPos cur_pos = DOWN;
    bool is_open = false;

    PID claw_PID = PID(1, 0, 0); //TODO: Tune.

    const double gear_ratio = 3.0; //TODO: move to constants file if needed.
};
