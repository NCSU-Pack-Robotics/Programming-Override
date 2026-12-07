#pragma once
#include "Constants.hpp"

#include "main.h"
#include <architecture/AbstractSubsystem.hpp>

/** The subsystem for the conveyor. The conveyor is the spinny thingy in the middle of the robot that the intake feeds into. */
class Conveyor : public AbstractSubsystem {
    friend class AbstractSubsystem;

public:
    void initialize() override;

    void periodic() override;

    void disabled_periodic() override;

    void shutdown() override;

    /**
     * Set the voltage (in milli-volts) of the conveyor in range [-12000,12000].
     * @param voltage The voltage in mV to set the conveyor to.
     */
    void set_voltage(int32_t voltage);

    /**
     * Set the power of the conveyor in range [-127, 127].
     * @param power The power to set the conveyor to.
     */
    void set_drive_power(int32_t power);

    /** Sets the conveyor to be braking. When it is in this state all methods that would usually move the conveyor will not work. When this method is called the conveyor is not
     * guaranteed to be braked, it will become braked when the next periodic loop runs if braking is still true.
     * @returns The previous brake state.
     */
    bool set_braking(bool braking);

    /**
     * Stops all motors immediately and sets powers/voltages to 0.
     */
    void brake_now();



    int32_t get_degrees();
private:
    /** The motor used for the conveyor */
    std::unique_ptr<pros::v5::Motor> conveyor_motor;

    /** The voltage of the conveyor */
    int32_t conveyor_voltage = 0;

    /** The power of the conveyor */
    int32_t conveyor_power = 0;

    /** The current braking state of the conveyor */
    bool braking;

    /** Type of drive control to use. */
    Constants::DriveType drive_type;

protected:
    Conveyor() = default;
};