#pragma once

#include "architecture/commands/InstantCommand.hpp"

class StartLiftingDown : public InstantCommand
{
protected:
    void execute() override;
};
