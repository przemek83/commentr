#pragma once

#include <QMetaType>

struct alignas(int) EditorActionsAvailability
{
    bool canUndo_{false};
    bool canRedo_{false};
    bool hasSelection_{false};
};

Q_DECLARE_METATYPE(EditorActionsAvailability)
