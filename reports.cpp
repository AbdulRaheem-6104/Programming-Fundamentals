#include "reports.h"

void printMeritList(){
    vector<vector<string> > s=listActiveStudents();
    for(int i=0;i<(int)s.size()-1;i++) for(int j=i+1;j<(int)s.size();j++) if(atof(s[j][4].c_str())>atof(s[i][4].c_str())){ vector<string> t=s[i]; s[i]=s[j]; s[j]=t; }
    cout<<left<<setw(8)<<"Rank"<<setw(15)<<"Roll"<<setw(25)<<"Name"<<setw(10)<<"CGPA"<<endl;
    for(int i=0;i<(int)s.size();i++) cout<<left<<setw(8)<<i+1<<setw(15)<<s[i][0]<<setw(25)<<s[i][1]<<setw(10)<<s[i][4]<<endl;
}

void printAttendanceDefaulters(){
    vector<vector<string> > sh=getShortageList();
    cout<<left<<setw(15)<<"Roll"<<setw(12)<<"Course"<<setw(12)<<"Percent"<<endl;
    for(int i=0;i<(int)sh.size();i++) cout<<left<<setw(15)<<sh[i][1]<<setw(12)<<sh[i][2]<<setw(12)<<getAttendancePct(sh[i][1],sh[i][2])<<endl;
}

void printFeeDefaulters(){ printRows(getHeader("fees.txt"),getDefaulters()); }

void printSemesterResult(){
    string sem; cout<<"Semester: ";cin>>sem; vector<vector<string> > st=listActiveStudents();
    cout<<left<<setw(15)<<"Roll"<<setw(25)<<"Name"<<setw(10)<<"CGPA"<<setw(15)<<"Attendance"<<endl;
    for(int i=0;i<(int)st.size();i++) cout<<left<<setw(15)<<st[i][0]<<setw(25)<<st[i][1]<<setw(10)<<st[i][4]<<setw(15)<<"See module"<<endl;
}

void printDepartmentSummary(){
    vector<vector<string> > s=listActiveStudents(); vector<string> depts; vector<int> counts; vector<double> sums;
    for(int i=0;i<(int)s.size();i++){
        int idx=-1; for(int j=0;j<(int)depts.size();j++) if(depts[j]==s[i][2]) idx=j;
        if(idx==-1){ depts.push_back(s[i][2]); counts.push_back(1); sums.push_back(atof(s[i][4].c_str())); }
        else{ counts[idx]++; sums[idx]+=atof(s[i][4].c_str()); }
    }
    cout<<left<<setw(30)<<"Department"<<setw(10)<<"Count"<<setw(10)<<"AvgCGPA"<<endl;
    for(int i=0;i<(int)depts.size();i++) cout<<left<<setw(30)<<depts[i]<<setw(10)<<counts[i]<<setw(10)<<(sums[i]/counts[i])<<endl;
}

void exportReportToFile(){
    ofstream out("exported_report.txt"); streambuf* old=cout.rdbuf(out.rdbuf());
    printMeritList();
    cout.rdbuf(old); out.close(); cout<<"Merit list exported to exported_report.txt\n";
}
