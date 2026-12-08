#pragma once

#include "architecture/commands/InstantCommand.hpp"

class StopLifting : public InstantCommand
{
protected:
    void execute() override;
};
