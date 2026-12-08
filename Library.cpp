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
