#include "fee_tracker.h"

bool digit2(string s,int i){ return i+1<(int)s.length() && s[i]>='0'&&s[i]<='9'&&s[i+1]>='0'&&s[i+1]<='9'; }
bool validDate(string d){ return d.length()==10 && digit2(d,0) && d[2]=='-' && digit2(d,3) && d[5]=='-' && digit2(d,6) && digit2(d,8); }
int toInt2(string s,int p){ return (s[p]-'0')*10 + (s[p+1]-'0'); }
int toInt4(string s,int p){ return (s[p]-'0')*1000+(s[p+1]-'0')*100+(s[p+2]-'0')*10+(s[p+3]-'0'); }
bool leap(int y){ return (y%400==0) || (y%4==0 && y%100!=0); }
int totalDays(string d){
    if(!validDate(d)) return 0; int day=toInt2(d,0), mon=toInt2(d,3), yr=toInt4(d,6);
    int md[12]={31,28,31,30,31,30,31,31,30,31,30,31}; int total=0;
    for(int y=0;y<yr;y++) total += leap(y)?366:365;
    for(int m=1;m<mon;m++){ total += md[m-1]; if(m==2 && leap(yr)) total++; }
    total += day; return total;
}
int daysBetween(string d1,string d2){ return totalDays(d2)-totalDays(d1); }

double computeLateFine(string roll,string semester){
    vector<vector<string> > fees=readTXT("fees.txt");
    for(int i=0;i<(int)fees.size();i++) if(fees[i][1]==roll && fees[i][2]==semester){
        double total=atof(fees[i][3].c_str()); int diff=daysBetween(fees[i][5],fees[i][6]); if(diff<=0) return 0; int weeks=diff/7; return total*0.02*weeks;
    }
    return 0;
}

void recordPayment(){
    string roll,sem,amount,date,method; cout<<"Roll: ";cin>>roll; cout<<"Semester: ";cin>>sem; cout<<"Amount paid: ";cin>>amount; cout<<"Payment date DD-MM-YYYY: ";cin>>date; cout<<"Method: ";cin>>method;
    if(!validDate(date)){ cout<<"Invalid date.\n"; return; }
    vector<string> header=getHeader("fees.txt"); vector<vector<string> > fees=readTXT("fees.txt");
    for(int i=0;i<(int)fees.size();i++) if(fees[i][1]==roll && fees[i][2]==sem){
        fees[i][4]=amount; fees[i][6]=date; fees[i][7]=method; double bal=atof(fees[i][3].c_str())-atof(amount.c_str()); fees[i][8]=(bal<=0?"paid":"partial");
        writeTXT("fees.txt",header,fees); cout<<"Payment recorded.\n"; return;
    }
    cout<<"Fee record not found.\n";
}

void generateReceipt(){
    string roll,sem; cout<<"Roll: ";cin>>roll; cout<<"Semester: ";cin>>sem;
    vector<vector<string> > fees=readTXT("fees.txt");
    for(int i=0;i<(int)fees.size();i++) if(fees[i][1]==roll && fees[i][2]==sem){
        double total=atof(fees[i][3].c_str()), paid=atof(fees[i][4].c_str()), fine=computeLateFine(roll,sem);
        cout<<setfill('=')<<setw(45)<<"="<<setfill(' ')<<endl;
        cout<<"FEE RECEIPT\nRoll: "<<roll<<" Semester: "<<sem<<endl;
        cout<<"Total Fee: "<<total<<"\nPaid: "<<paid<<"\nLate Fine: "<<fine<<"\nBalance: "<<(total+fine-paid)<<endl;
        cout<<setfill('=')<<setw(45)<<"="<<setfill(' ')<<endl; return;
    }
    cout<<"Record not found.\n";
}

vector<vector<string> > getDefaulters(){
    vector<vector<string> > fees=readTXT("fees.txt"), ans;
    for(int i=0;i<(int)fees.size();i++){ double total=atof(fees[i][3].c_str()), paid=atof(fees[i][4].c_str()); if(total-paid>0) ans.push_back(fees[i]); }
    for(int i=0;i<(int)ans.size()-1;i++) for(int j=0;j<(int)ans.size()-i-1;j++){
        double bj=atof(ans[j][3].c_str())-atof(ans[j][4].c_str()); double bk=atof(ans[j+1][3].c_str())-atof(ans[j+1][4].c_str());
        if(bj<bk){ vector<string> t=ans[j]; ans[j]=ans[j+1]; ans[j+1]=t; }
    }
    return ans;
}
