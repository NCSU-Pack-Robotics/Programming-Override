#pragma once

#include "architecture/AbstractSubsystem.hpp"
#include "Constants.hpp"
#include "motors.hpp"
#include "motor_group.hpp"
#include "ports.hpp"
#include "rotation.hpp"

/** Subsystem for the lift, which is a motor that moves the claw very high in the sky. */
class Lift : public AbstractSubsystem {
    friend class AbstractSubsystem;

public:
    void initialize() override;

    void periodic() override;

    void disabled_periodic() override;

    void shutdown() override;

    /** Sets the lift to be braking. When it is in this state all methods that would usually move the lift will not work. When this method is called the lift is not
     * guaranteed to be braked, it will become braked when the next periodic loop runs if braking is still true.
     * @returns The previous brake state.
     */
    bool set_braking(bool braking);

    /**
     * Stops all motors immediately and sets powers/voltages to 0.
     */
    void brake_now();

    void set_target(int32_t centidegrees);
    int32_t get_target() const;
    int32_t get_position() const;

    /** Manual voltage ramp: -1 down, 0 stopped, 1 up. */
    void set_manual_direction(int direction);

    static constexpr int32_t LIFT_BOTTOM{100};
    static constexpr int32_t LIFT_TOP{9900};

private:

    /** The motors used for the lift */
    pros::MotorGroup lift_motors{{Ports::LIFT_MOTOR_PORT_A, Ports::LIFT_MOTOR_PORT_B}, pros::v5::MotorGears::green, pros::v5::MotorUnits::degrees};
    pros::Rotation lift_rot_sensor{Ports::LIFT_ROT_SENS_PORT};

    /** The voltage of the lift */
    int32_t lift_voltage = 0;

    /** The power of the lift */
    int32_t lift_power = 0;

    int32_t lift_target{LIFT_BOTTOM};



    /** The current braking state of the lift */
    bool braking = false;

    /** Type of drive control to use. */
    Constants::DriveType drive_type;

    enum class Mode { Stopped, Manual, Position };

    Mode mode = Mode::Stopped;
    int manual_direction = 0;
    uint32_t ramp_started_ms = 0;
    bool manual_limit_hold = false;
};
