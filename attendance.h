#ifndef ATTENDANCE_H
#define ATTENDANCE_H
#include "filehandler.h"
#include "course_ops.h"
void markAttendance();
double getAttendancePct(string roll, string courseCode);
vector<vector<string> > getShortageList();
bool undoLastSession();
void printDailySheet();
#endif
