#include "attendance.h"
static vector<vector<string> > backupAttendance;
static bool hasBackup=false;

void markAttendance(){
    string course,date; cout<<"Course code: ";cin>>course; cout<<"Date DD-MM-YYYY: ";cin>>date;
    vector<vector<string> > enrolled=listEnrolledStudents(course); backupAttendance=readTXT("attendance_log.txt"); hasBackup=true;
    for(int i=0;i<(int)enrolled.size();i++){
        char s; cout<<"Status for "<<enrolled[i][1]<<" (P/A/L): "; cin>>s;
        if(s!='P'&&s!='A'&&s!='L') s='A';
        vector<string> row; row.push_back("NEW"+enrolled[i][1]+course); row.push_back(enrolled[i][1]); row.push_back(course); row.push_back(date); string ss=""; ss+=s; row.push_back(ss);
        appendTXT("attendance_log.txt",row);
    }
    cout<<"Attendance saved.\n";
}

double getAttendancePct(string roll, string courseCode){
    vector<vector<string> > a=readTXT("attendance_log.txt"); double score=0,total=0;
    for(int i=0;i<(int)a.size();i++) if(a[i][1]==roll && a[i][2]==courseCode){ total++; if(a[i][4]=="P") score+=1; else if(a[i][4]=="L") score+=0.5; }
    if(total==0) return 0; return (score/total)*100.0;
}

vector<vector<string> > getShortageList(){
    vector<vector<string> > e=readTXT("enrollments.txt"), ans;
    for(int i=0;i<(int)e.size();i++) if(e[i][5]=="active" && getAttendancePct(e[i][1],e[i][2])<75.0) ans.push_back(e[i]);
    return ans;
}

bool undoLastSession(){
    if(!hasBackup) return false;
    writeTXT("attendance_log.txt",getHeader("attendance_log.txt"),backupAttendance); hasBackup=false; return true;
}

void printDailySheet(){
    string course,date; cout<<"Course code: ";cin>>course; cout<<"Date: ";cin>>date;
    vector<vector<string> > a=readTXT("attendance_log.txt"), rows;
    for(int i=0;i<(int)a.size();i++) if(a[i][2]==course && a[i][3]==date) rows.push_back(a[i]);
    printRows(getHeader("attendance_log.txt"),rows);
}
