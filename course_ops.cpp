#include "course_ops.h"

string enrollResultMessage(EnrollResult r){
    if(r==ENROLL_SUCCESS) return "Enrollment successful";
    if(r==STUDENT_INACTIVE) return "Student not found or inactive";
    if(r==COURSE_NOT_FOUND) return "Course not found";
    if(r==COURSE_FULL) return "Course seats full";
    if(r==ALREADY_ENROLLED) return "Student already enrolled";
    if(r==CREDIT_LIMIT_EXCEEDED) return "Credit load exceeds 21 hours";
    return "Prerequisite not passed";
}

int enrolledCount(string course){
    vector<vector<string> > e=readTXT("enrollments.txt"); int count=0;
    for(int i=0;i<(int)e.size();i++) if(e[i][2]==course && e[i][5]=="active") count++;
    return count;
}

int courseCredits(string course){ vector<string> c=findRow("courses.txt",0,course); if(c.size()>2) return atoi(c[2].c_str()); return 0; }

int getCreditLoad(string roll, string semester){
    vector<vector<string> > e=readTXT("enrollments.txt"); int total=0;
    for(int i=0;i<(int)e.size();i++) if(e[i][1]==roll && e[i][3]==semester && e[i][5]=="active") total += courseCredits(e[i][2]);
    return total;
}

bool checkPrerequisite(string roll, string courseCode){
    vector<string> c=findRow("courses.txt",0,courseCode); if(c.size()<7) return false;
    string pre=c[6]; if(pre=="NONE") return true;
    vector<vector<string> > e=readTXT("enrollments.txt");
    for(int i=0;i<(int)e.size();i++) if(e[i][1]==roll && e[i][2]==pre && e[i][5]=="active") return true;
    return false;
}

EnrollResult enrollStudent(string roll, string course, string semester){
    vector<string> st=searchByRoll(roll); if(st.size()==0 || st[5]!="active") return STUDENT_INACTIVE;
    vector<string> c=findRow("courses.txt",0,course); if(c.size()==0) return COURSE_NOT_FOUND;
    int capacity=atoi(c[4].c_str()); if(enrolledCount(course)>=capacity) return COURSE_FULL;
    vector<vector<string> > e=readTXT("enrollments.txt");
    for(int i=0;i<(int)e.size();i++) if(e[i][1]==roll && e[i][2]==course && e[i][3]==semester && e[i][5]=="active") return ALREADY_ENROLLED;
    if(getCreditLoad(roll,semester)+atoi(c[2].c_str())>21) return CREDIT_LIMIT_EXCEEDED;
    if(!checkPrerequisite(roll,course)) return PREREQ_NOT_PASSED;
    vector<string> row; row.push_back("E"+roll.substr(5,2)+roll.substr(8,2)+course); row.push_back(roll); row.push_back(course); row.push_back(semester); row.push_back("01-01-2026"); row.push_back("active");
    appendTXT("enrollments.txt",row); return ENROLL_SUCCESS;
}

void enrollStudentMenu(){ string roll,course,sem; cout<<"Roll: ";cin>>roll; cout<<"Course code: ";cin>>course; cout<<"Semester: ";cin>>sem; cout<<enrollResultMessage(enrollStudent(roll,course,sem))<<endl; }

void dropCourse(){
    string roll,course,sem; cout<<"Roll: ";cin>>roll; cout<<"Course: ";cin>>course; cout<<"Semester: ";cin>>sem;
    vector<vector<string> > a=readTXT("attendance_log.txt");
    for(int i=0;i<(int)a.size();i++) if(a[i][1]==roll && a[i][2]==course){ cout<<"Cannot drop. Attendance already exists.\n"; return; }
    vector<string> header=getHeader("enrollments.txt"); vector<vector<string> > e=readTXT("enrollments.txt");
    for(int i=0;i<(int)e.size();i++) if(e[i][1]==roll && e[i][2]==course && e[i][3]==sem){ e[i][5]="dropped"; writeTXT("enrollments.txt",header,e); cout<<"Course dropped.\n"; return; }
    cout<<"Enrollment not found.\n";
}

vector<vector<string> > listEnrolledStudents(string courseCode){
    vector<vector<string> > e=readTXT("enrollments.txt"), ans;
    for(int i=0;i<(int)e.size();i++) if(e[i][2]==courseCode && e[i][5]=="active") ans.push_back(e[i]);
    return ans;
}
