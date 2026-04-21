#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
using namespace std;

// STRING LENGTH
int length(const string &s) {
    int count = 0;
    while (s[count] != '\0') count++;
    return count;
}

// OPERATORS AND VARIABLES
bool variable(char c) {
    return (c >= 'A' && c <= 'Z');
}

bool operators(char c) {
    return (c=='!' || c=='&' || c=='|' || c=='>' || c=='=');
}

// TOKENIZE EXPRESSIONS FIRSST
int tokenize(const string &input, char tokens[][4]) {
    int count = 0;
    int len = length(input);

    for (int i = 0; i < len; i++) {
        char c = input[i];
        if (c == ' ') continue;

        if (!variable(c) && !operators(c) && c!='(' && c!=')') return -1;

        if (operators(c)) {
            if (i+1 < len && operators(input[i+1])) return -2;
            tokens[count][0] = c; tokens[count][1] = '\0'; count++; continue;
        }
        if (variable(c) || c=='(' || c==')') {
            tokens[count][0] = c; tokens[count][1] = '\0'; count++; continue;
        }
    }
    return count;
}

// OPERATOR PRECEDENCE CHECK KERNE KE LIYE
int p_checker(char op) {
    if (op=='!') return 5;
    if (op=='&') return 4;
    if (op=='|') return 3;
    if (op=='>') return 2;
    if (op=='=') return 1;
    return -1;
}

bool op(char c) { return operators(c); }
bool var(char c) { return variable(c); }

// INFIX TO POSTFIX
int infixToPostfix(char tokens[][4], int tokenCount, char output[][4]) {
    char opStack[200];
    int top = -1;
    int outCount = 0;

    for (int i = 0; i < tokenCount; i++) {
        char c = tokens[i][0];

        if (var(c)) {
            output[outCount][0] = c;
            output[outCount][1] = '\0';
            outCount++;
            continue;
        }

        if (c == '(') { opStack[++top] = c; continue; }

        if (c == ')') {
            bool foundOpen = false;
            while (top >= 0) {
                if (opStack[top] == '(') { foundOpen=true; top--; break; }
                output[outCount][0]=opStack[top]; output[outCount][1]='\0'; outCount++; top--;
            }
            if (!foundOpen) return -1;
            continue;
        }

        if (op(c)) {
            if (i>0) {
                char prev=tokens[i-1][0];
                if ((op(prev)&&prev!='!') || prev=='(') return -1;
            }

            while (top>=0 && op(opStack[top])) {
                int p1=p_checker(c), p2=p_checker(opStack[top]);
                bool leftAssoc=(c!='!');
                if ((leftAssoc && p1<=p2) || (!leftAssoc && p1<p2)) {
                    output[outCount][0]=opStack[top]; output[outCount][1]='\0'; outCount++; top--;
                } else break;
            }
            opStack[++top]=c;
            continue;
        }
    }

    while (top>=0) {
        if (opStack[top]=='(') return -1;
        output[outCount][0]=opStack[top]; output[outCount][1]='\0'; outCount++; top--;
    }
    return outCount;
}

// LOGICAL OPERATIONS DECLARATIONS
bool op_not(bool a) { return !a; }
bool op_and(bool a, bool b) { return a && b; }
bool op_or(bool a, bool b) { return a || b; }
bool op_implies(bool a, bool b) { return !a || b; }
bool op_equiv(bool a, bool b) { return a == b; }

// POSTFIX EVALUATION
bool evaluatePostfix(char postfix[][4], int count, bool values[]) {
    bool stack[200];
    int top = -1;

    for (int i=0;i<count;i++){
        char c=postfix[i][0];

        if (variable(c)) stack[++top] = values[c-'A'];
        else if (c=='!') {
            bool a=stack[top--];
            stack[++top]=op_not(a);
        }
        else {
            bool b=stack[top--];
            bool a=stack[top--];
            bool res;
            if (c=='&') res=op_and(a,b);
            else if (c=='|') res=op_or(a,b);
            else if (c=='>') res=op_implies(a,b);
            else res=op_equiv(a,b);
            stack[++top]=res;
        }
    }

    return stack[top];
}

// TRUTH TABLE
void generateTruthTable(char postfix[][4], int pCount, char vars[], int nVars, string &outputStr){
    int rows=1<<nVars;
    bool values[26];

    int i=0;
    while(i<nVars){ outputStr += vars[i] + string(" "); i++; }
    outputStr += "| Result" + string("\n") + "----------------" + string("\n");

    int r=0;
    while(r<rows){
        int j=0;
        while(j<nVars){
            values[vars[j]-'A'] = (r & (1<<(nVars-j-1)))?1:0;
            outputStr += values[vars[j]-'A']?'1':'0';
            outputStr += " ";
            j++;
        }
        bool res=evaluatePostfix(postfix,pCount,values);
        outputStr += res?'1':'0';
        outputStr += "\n";
        r++;
    }
}

// FILE HANDLING
void save_as_txt(const string &filename, const string &data) {
    ofstream fileout(filename.c_str(), ios::out);
    if (!fileout) { cout << "Error creating TXT file." << endl; return; }
    fileout << "ALRS Output" << endl;
    time_t now = time(0);
    fileout << "Timestamp: " << ctime(&now);
    fileout << "---------------------------------" << endl;
    fileout << data;
    fileout << "---------------------------------" << endl;
    fileout.close();
    cout << "TXT saved to " << filename << endl;
}

void save_as_csv(const string &filename, const string &data) {
    ofstream fileout(filename.c_str(), ios::out);
    if (!fileout) { cout << "Error creating CSV file." << endl; return; }

    string csv = data;
    for (int i=0;i<csv.size();i++)
        if (csv[i]==' ') csv[i]=',';

    fileout << csv;
    fileout.close();
    cout << "CSV saved to " << filename << endl;
}

void saveResults(const string &data) {
    cout << "Save results? 1=No, 2=TXT, 3=CSV : ";
    char choice; cin >> choice; cin.ignore();
    if (choice=='1') { cout<<"Not saved." << endl; return; }
    if (choice=='2') save_as_txt("results.txt", data);
    else if (choice=='3') save_as_csv("results.csv", data);
    else cout<<"Invalid choice." << endl;
}

// MAIN MENU
int main() {
    char tokens[100][4], postfix[100][4];
    string input;
    char choice;

    cout << "\n==== Automated Logical Reasoning System ====" << endl;
    cout << "1. Generate truth table for expression" << endl;
    cout << "2. Validate an argument (premises -> conclusion)" << endl;
    cout << "3. Check equivalence of two expressions" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice; 
    cin.ignore();

    // ---------- OPTION 1 ----------
    if(choice=='1'){
        cout<<"Enter logical expression: ";
        getline(cin,input);

        int tCount=tokenize(input,tokens);
        if(tCount<0){ cout<<"Error in input." << endl; return 0; }

        int pCount=infixToPostfix(tokens,tCount,postfix);
        if(pCount<0) return 0;

        char vars[5]; int nVars=0;
        int i=0;
        while(i<tCount){
            char c=tokens[i][0];
            if(variable(c)){
                bool exist=false;
                int j=0;
                while(j<nVars){ if(vars[j]==c) exist=true; j++; }
                if(!exist) vars[nVars++]=c;
            }
            i++;
        }

        string outputStr;
        generateTruthTable(postfix,pCount,vars,nVars,outputStr);
        cout << outputStr;

        saveResults(outputStr);
        return 0;
    }
if(choice=='2'){
        cout<<"Enter number of premises (1-5): ";
        int n; cin>>n; cin.ignore();
        if(n<1||n>5){ cout<<"Invalid.\n"; return 0; }

        string premises[5], conclusion;
        for(int i=0;i<n;i++){
            cout<<"Premise "<<i+1<<": ";
            getline(cin,premises[i]);
        }
        cout<<"Conclusion: ";
        getline(cin,conclusion);

        char vars[10]; int nVars=0;
        char premPost[5][100][4]; 
        int premCount[5];

        for(int i=0;i<n;i++){
            int t=tokenize(premises[i],tokens);
            premCount[i]=infixToPostfix(tokens,t,premPost[i]);
            if(premCount[i]<0) return 0;

            for(int j=0;j<t;j++){
                char c=tokens[j][0];
                if(variable(c)){
                    bool f=false;
                    for(int k=0;k<nVars;k++) if(vars[k]==c) f=true;
                    if(!f) vars[nVars++]=c;
                }
            }
        }

        int t=tokenize(conclusion,tokens);
        char conclPost[100][4];
        int conclCount=infixToPostfix(tokens,t,conclPost);

        bool values[26];
        bool valid=true;
        int rows=1<<nVars;
        string outputStr;

        for(int r=0;r<rows;r++){
            for(int i=0;i<nVars;i++)
                values[vars[i]-'A']=(r&(1<<(nVars-i-1)))?1:0;

            bool allPrem=true;
            for(int i=0;i<n;i++)
                if(!evaluatePostfix(premPost[i],premCount[i],values))
                    allPrem=false;

            bool concl=evaluatePostfix(conclPost,conclCount,values);

            if(allPrem && !concl){
                valid=false;
                outputStr+="Counterexample: ";
                for(int i=0;i<nVars;i++)
                    outputStr+=vars[i]+string("=")+(values[vars[i]-'A']?'1':'0')+" ";
                outputStr+="\n";
            }
        }

        outputStr += valid ? "Argument VALID.\n" : "Argument INVALID.\n";
        cout << outputStr;

        saveResults(outputStr);
        return 0;
    }
    // ---------- OPTION 3 ----------
    if(choice=='3'){
        string A,B;
        cout<<"Enter first expression: "; getline(cin,A);
        cout<<"Enter second expression: "; getline(cin,B);

        char tokensA[100][4], tokensB[100][4];
        char postA[100][4], postB[100][4];

        int tA=tokenize(A,tokensA), tB=tokenize(B,tokensB);
        if(tA<0||tB<0){ cout<<"Token error." << endl; return 0; }

        int pA=infixToPostfix(tokensA,tA,postA);
        int pB=infixToPostfix(tokensB,tB,postB);
        if(pA<0||pB<0){ cout<<"Parsing error." << endl; return 0; }

        char vars[10]; int nVars=0;

        int i=0;
        while(i<tA){ char c=tokensA[i][0]; if(variable(c)){ bool f=false; int j=0; while(j<nVars){ if(vars[j]==c) f=true; j++; } if(!f) vars[nVars++]=c; } i++; }
        i=0;
        while(i<tB){ char c=tokensB[i][0]; if(variable(c)){ bool f=false; int j=0; while(j<nVars){ if(vars[j]==c) f=true; j++; } if(!f) vars[nVars++]=c; } i++; }

        int rows=1<<nVars;
        bool values[26];
        bool equivalent=true;
        string outputStr;

        int r=0;
        while(r<rows){
            int j=0;
            while(j<nVars){ values[vars[j]-'A']=(r&(1<<(nVars-j-1)))?1:0; j++; }

            bool v1=evaluatePostfix(postA,pA,values);
            bool v2=evaluatePostfix(postB,pB,values);

            if(v1!=v2){
                equivalent=false;
                j=0;
                outputStr+="Difference: ";
                while(j<nVars){ outputStr += vars[j] + string("=") + (values[vars[j]-'A']?'1':'0') + " "; j++; }
                outputStr += "A="; outputStr += v1?'1':'0';
                outputStr += " B="; outputStr += v2?'1':'0';
                outputStr += "\n";
            }
            r++;
        }

        outputStr += equivalent ? "Expressions are EQUIVALENT." : "Not equivalent.";
        cout << outputStr << endl;

        saveResults(outputStr);
        return 0;
    }

    // ---------- OPTION 4 ----------
    if(choice=='4'){ return 0; }

    cout<<"Invalid choice." << endl;
    return 0;
}

