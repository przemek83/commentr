#pragma once

#include <QMetaType>

struct alignas(int) EditorActionsAvailability
{
    bool canUndo{false};
    bool canRedo{false};
    bool hasSelection{false};
};

Q_DECLARE_METATYPE(EditorActionsAvailability)