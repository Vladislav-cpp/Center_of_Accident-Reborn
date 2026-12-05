#pragma once

#include <memory>
#include <vector>

struct Commands;
struct Command;

class WorldSimulation {
public:
	void Update(Commands m_mCommands);

private:
	void ExecuteCommands(std::vector<std::unique_ptr<Command>>& m_mCommands);
	//std::vector<std::unique_ptr<Command>> m_mCommands;
};
