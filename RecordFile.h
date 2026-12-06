#pragma once

#include <QString>

class Organizer;

bool writeRecords(const QString& path, const Organizer& organizer, QString& error);