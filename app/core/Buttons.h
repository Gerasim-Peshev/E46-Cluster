#pragma once
#include <QObject>

// Steering-wheel buttons the cluster uses (the up/down arrows belong to the radio).
namespace Input {
Q_NAMESPACE
enum class Button { RT, Voice };
Q_ENUM_NS(Button)
enum class Press { Short, Long };
Q_ENUM_NS(Press)
} // namespace Input
