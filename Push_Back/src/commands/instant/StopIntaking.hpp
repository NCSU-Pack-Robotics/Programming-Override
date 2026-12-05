#pragma once
#include "architecture/commands/InstantCommand.hpp"

class StopIntaking : public InstantCommand {
public:
    StopIntaking();
protected:
    void execute() override;
};
