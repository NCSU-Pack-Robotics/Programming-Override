#include "ButtonMappings.hpp"

#include "commands/instant/LiftAccelerate.hpp"
#include "commands/instant/StartIntakingIn.hpp"
#include "commands/instant/StartIntakingOut.hpp"
#include "commands/instant/StartLiftingDown.hpp"
#include "commands/instant/StartLiftingUp.hpp"
#include "commands/instant/StopIntaking.hpp"
#include "commands/instant/StopLifting.hpp"


// Definition of BINDS
#if THINK
// Chris's bindings
std::unordered_map<pros::controller_digital_e_t, std::array<std::optional<std::function<std::unique_ptr<Command>()>>, 3>> BINDS {
             {pros::E_CONTROLLER_DIGITAL_L1, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_L2, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_R1, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_R2, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_UP, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_DOWN, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_LEFT, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_RIGHT, {std::nullopt, std::nullopt, std::nullopt}},
             {pros::E_CONTROLLER_DIGITAL_X, {[]{ return std::make_unique<StartIntakeEnd>(); }, std::nullopt, []{ return std::make_unique<StopIntakeEnd>(); }}},
             {pros::E_CONTROLLER_DIGITAL_B, {[]{ return std::make_unique<StartIntakeFull>(); }, std::nullopt, []{ return std::make_unique<StopIntakeFull>(); }}},
             {pros::E_CONTROLLER_DIGITAL_Y, {std::nullopt, []{ return std::make_unique<StartColorSorting>(); }, []{ return std::make_unique<StopColorSorting>(); }}},
             {pros::E_CONTROLLER_DIGITAL_A, {[] { return std::make_unique<ToggleLift>(); }, std::nullopt, std::nullopt}}
};
#elif DO
// Garret's bindings
std::unordered_map<pros::controller_digital_e_t, std::array<std::optional<std::function<std::unique_ptr<Command>()>>, 3>> BINDS {
         {pros::E_CONTROLLER_DIGITAL_L1, {[]{ return std::make_unique<StartIntakingIn>(); }, std::nullopt, []{ return std::make_unique<StopIntaking>(); }}},
         {pros::E_CONTROLLER_DIGITAL_L2, {[]{ return std::make_unique<StartIntakingOut>(); }, std::nullopt, []{ return std::make_unique<StopIntaking>(); }}},
         {pros::E_CONTROLLER_DIGITAL_R1, {[]{ return std::make_unique<StartLiftingUp>(); }, []{ return std::make_unique<LiftAccelerate>(); }, []{ return std::make_unique<StopLifting>(); }}},
         {pros::E_CONTROLLER_DIGITAL_R2, {[]{ return std::make_unique<StartLiftingDown>(); }, []{ return std::make_unique<LiftAccelerate>(); }, []{ return std::make_unique<StopLifting>(); }}},
         {pros::E_CONTROLLER_DIGITAL_UP, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_DOWN, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_LEFT, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_RIGHT, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_X, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_B, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_Y, {std::nullopt, std::nullopt, std::nullopt}},
         {pros::E_CONTROLLER_DIGITAL_A, {std::nullopt, std::nullopt, std::nullopt}}
};
#endif
