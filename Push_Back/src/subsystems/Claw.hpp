#pragma once

#include "main.h"
#include "math/PID.hpp"
#include <adi.hpp>
#include <ports.hpp>
#include <architecture/AbstractSubsystem.hpp>
#include "Config.hpp"

/** A subsystem for the claw. The claw has a piston to open/close and can also rotate using a motor. It holds the game pieces. */
class Claw : public AbstractSubsystem
{
    friend class AbstractSystem;
public:
    enum ClawPos { //TODO: tune values.
        DOWN,
        LEVEL,
        UP
    };

    static constexpr std::array<double, 3> ClawPosList = {
        0.0,
        90.0,
        180.0,
    };

    void periodic() override;

    void initialize() override;

    /**
     * Opens or closes the claw. 
    */ 
    void toggle();

    /**
     * Sets the new position of the claw
     * @param new_pos The new position to turn the claw to.
     */
    void set_claw_pos(ClawPos new_pos);

    /**
     * Returns the current claw position.
     * @return the current claw position as a ClawPos.
     */
    ClawPos get_current_pos();

    void disabled_periodic() override;

    void shutdown() override;
private:
    pros::adi::DigitalOut claw_piston = pros::adi::DigitalOut(Ports::CLAW_PISTON_PORT);
    pros::Motor claw_motor = pros::Motor(Ports::CLAW_MOTOR_PORT);

    ClawPos cur_pos = DOWN;
    bool is_open = false;

    PID claw_PID{Constants::PID::Claw::Position::Kp, Constants::PID::Claw::Position::Ki, Constants::PID::Claw::Position::Kd}; //TODO: Tune.

    const double gear_ratio = 3.0; //TODO: move to constants file if needed.
};
