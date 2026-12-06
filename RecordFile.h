#pragma once

#include <memory>
#include <vector>
#include <QString>
#include "Record.h"

using namespace std;

class Organizer;

bool readRecords(const QString& path,
                 vector<unique_ptr<Record>>& records,
                 QString& error);

bool writeRecords(const QString& path,
                  const Organizer& organizer,
                  QString& error);