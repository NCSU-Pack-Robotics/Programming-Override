#pragma once

#include "architecture/commands/InstantCommand.hpp"

class StartLiftingUp : public InstantCommand
{
protected:
    void execute() override;
};
