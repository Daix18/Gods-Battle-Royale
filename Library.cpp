#include "Library.h"

God* FindGodById(int id, vector<God>& gods) {
    for (God& god : gods) {
        if (god.getId() == id)
            return &god;
    }
    return nullptr;
}


God* FindGodById(int id, vector<God*>& gods) {
    for (God* god : gods) {
        if (god->getId() == id)
            return god;
    }
    return nullptr;
}


void EraseGodOfList(int id, vector<God*>& gods) {
    for (int i = 0; i < gods.size(); i++) {
        if (gods[i]->getId() == id) {
            gods.erase(gods.begin() + i);
            break;
        }
    }
}

Tool* FindToolById(int id, vector<Tool*>& tools)
{
    for (Tool* tool : tools) {
        if (tool->getId() == id)
            return tool;
    }
    return nullptr;
}

Tool* FindToolById(int id, vector<Tool>& tools)
{
    for (Tool& tool : tools) {
        if (tool.getId() == id)
            return &tool;
    }
    return nullptr;
}

bool IsGodInList(God* god, vector<God*>& gods)
{
    for (God* current : gods)
    {
        if (current->getId() == god->getId())
            return true;
    }

    return false;
}

void UpdateGodLists(God* winner, God* loser, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods)
{
    if (!IsGodInList(winner, winnerGods) &&
        !IsGodInList(winner, loserGods))
    {
        winnerGods.push_back(winner);
    }

    if (IsGodInList(loser, loserGods))
    {
        EraseGodOfList(loser->getId(), loserGods);
        EraseGodOfList(loser->getId(), winnerGods);
        EraseGodOfList(loser->getId(), restGods);
    }
    else
    {
        EraseGodOfList(loser->getId(), winnerGods);
        loserGods.push_back(loser);
    }
}
