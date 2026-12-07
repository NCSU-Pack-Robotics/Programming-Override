#pragma once

#include "architecture/commands/InstantCommand.hpp"


class CycleClaw : public InstantCommand {
public:
    CycleClaw() = default;

    void execute() override;
};
