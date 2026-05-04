/*
 * ╔══════════════════════════════════════════════╗
 * ║       STUDENT MANAGEMENT SYSTEM  v4.0       ║
 * ║  C++ | Binary File + Index | ANSI Color     ║
 * ╚══════════════════════════════════════════════╝
 *
 *  Data file  : students.dat  — fixed-size binary records
 *  Index file : students.idx  — maps Roll ID → file offset
 *
 *  Every lookup (search/update/delete) uses the index
 *  to seek DIRECTLY to the record — no linear scanning.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cstring>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

// ══════════════════════════════════════════════════════
//  ANSI COLOR MACROS
// ══════════════════════════════════════════════════════
#define RST   "\033[0m"
#define BOLD  "\033[1m"
#define DIM   "\033[2m"
#define RED   "\033[31m"
#define GREEN "\033[32m"
#define CYAN  "\033[36m"
#define BR    "\033[1;31m"
#define BG    "\033[1;32m"
#define BY    "\033[1;33m"
#define BB    "\033[1;34m"
#define BM    "\033[1;35m"
#define BC    "\033[1;36m"
#define BW    "\033[1;37m"
#define BGNG  "\033[42m"
#define BGRG  "\033[41m"
#define BGBL  "\033[44m"
#define YELLOW "\033[33m"

// ══════════════════════════════════════════════════════
//  STUDENT STRUCT
// ══════════════════════════════════════════════════════
const string DAT_FILE = "students.dat";
const string IDX_FILE = "students.idx";

struct Student {
    int   id;
    char  admNo[20];
    char  name[60];
    char  dob[12];
    int   age;
    char  gender[12];
    char  bloodGroup[6];
    char  department[50];
    int   year;
    char  section[5];
    float cgpa;
    float attendance;
    char  phone[15];
    char  email[70];
    char  address[120];
    char  guardianName[60];
    char  guardianPhone[15];
    char  hosteller[15];
};

// ══════════════════════════════════════════════════════
//  INDEX ENTRY  — Roll ID mapped to byte offset in .dat
// ══════════════════════════════════════════════════════
struct IndexEntry {
    int  id;
    long offset;   // byte position of this record in students.dat
};

// ══════════════════════════════════════════════════════
//  INDEX OPERATIONS
// ══════════════════════════════════════════════════════

// Load the entire index into a vector
vector<IndexEntry> loadIndex() {
    vector<IndexEntry> idx;
    ifstream f(IDX_FILE, ios::binary);
    if (!f) return idx;
    IndexEntry e;
    while (f.read(reinterpret_cast<char*>(&e), sizeof(IndexEntry)))
        idx.push_back(e);
    f.close();
    return idx;
}

// Write the entire index vector back to disk
void saveIndex(const vector<IndexEntry>& idx) {
    ofstream f(IDX_FILE, ios::binary | ios::trunc);
    for (const auto& e : idx)
        f.write(reinterpret_cast<const char*>(&e), sizeof(IndexEntry));
    f.close();
}

// Append one new entry to the index file
void appendIndex(int id, long offset) {
    ofstream f(IDX_FILE, ios::binary | ios::app);
    IndexEntry e{id, offset};
    f.write(reinterpret_cast<char*>(&e), sizeof(IndexEntry));
    f.close();
}

// Find offset for a given ID; returns -1 if not found
long findOffset(int id) {
    vector<IndexEntry> idx = loadIndex();
    for (const auto& e : idx)
        if (e.id == id) return e.offset;
    return -1L;
}

// Check existence via index
bool exists(int id) { return findOffset(id) != -1L; }

// Remove one entry from the index by ID
void removeFromIndex(int id) {
    vector<IndexEntry> idx = loadIndex();
    idx.erase(remove_if(idx.begin(), idx.end(),
        [id](const IndexEntry& e){ return e.id == id; }), idx.end());
    saveIndex(idx);
}

// ══════════════════════════════════════════════════════
//  UI UTILITIES
// ══════════════════════════════════════════════════════

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n" << DIM << "  Press Enter to return to menu..." << RST;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(char ch, int len, const char* color) {
    cout << color;
    for (int i = 0; i < len; i++) cout << ch;
    cout << RST << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "\n";
    printLine('=', 60, BC);
    cout << BC << "  " << BOLD << left << setw(58) << title << RST << "\n";
    printLine('=', 60, BC);
    cout << "\n";
}

void msgOk(const string& m)   { cout << "\n" << BGNG << BW << BOLD << "  DONE  " << m << "  " << RST << "\n"; }
void msgErr(const string& m)  { cout << "\n" << BGRG << BW << BOLD << "  ERR   " << m << "  " << RST << "\n"; }
void msgInfo(const string& m) { cout << "\n" << BY   << BOLD << "  INFO  " << m << RST << "\n"; }

void lbl(const string& s) {
    cout << BC << "  > " << RST << BOLD << left << setw(28) << s << ": " << RST << GREEN;
}

// ══════════════════════════════════════════════════════
//  INPUT HELPERS
// ══════════════════════════════════════════════════════

void flushIn() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void readInt(int& v, int lo, int hi, const string& s) {
    while (true) {
        lbl(s);
        if (!(cin >> v)) { flushIn(); cout << RST; msgErr("Enter a valid integer."); continue; }
        flushIn(); cout << RST;
        if (v < lo || v > hi) {
            msgErr("Must be between " + to_string(lo) + " and " + to_string(hi) + ".");
            continue;
        }
        break;
    }
}

void readFloat(float& v, float lo, float hi, const string& s) {
    while (true) {
        lbl(s);
        if (!(cin >> v)) { flushIn(); cout << RST; msgErr("Enter a valid number."); continue; }
        flushIn(); cout << RST;
        if (v < lo || v > hi) {
            ostringstream o;
            o << "Must be between " << fixed << setprecision(1) << lo << " and " << hi << ".";
            msgErr(o.str()); continue;
        }
        break;
    }
}

void readStr(char* dest, int maxLen, const string& s) {
    while (true) {
        lbl(s);
        string inp; getline(cin, inp); cout << RST;
        size_t st = inp.find_first_not_of(" \t");
        if (st == string::npos) { msgErr("Field cannot be empty."); continue; }
        inp = inp.substr(st);
        size_t en = inp.find_last_not_of(" \t");
        if (en != string::npos) inp = inp.substr(0, en + 1);
        if ((int)inp.size() >= maxLen) {
            msgErr("Too long (max " + to_string(maxLen - 1) + " chars)."); continue;
        }
        strncpy(dest, inp.c_str(), maxLen - 1);
        dest[maxLen - 1] = '\0';
        break;
    }
}

// ══════════════════════════════════════════════════════
//  VALIDATORS
// ══════════════════════════════════════════════════════

bool isAlphaSpace(const char* s) {
    for (int i = 0; s[i]; i++)
        if (!isalpha(s[i]) && s[i] != ' ') return false;
    return strlen(s) > 0;
}
bool isPhone(const char* s) {
    if (strlen(s) != 10) return false;
    for (int i = 0; s[i]; i++) if (!isdigit(s[i])) return false;
    return true;
}
bool isEmail(const char* s) {
    string e(s);
    size_t at = e.find('@');
    if (at == string::npos || at == 0) return false;
    size_t dot = e.find('.', at);
    if (dot == string::npos || dot == at+1 || dot >= e.size()-1) return false;
    return true;
}
bool isDOB(const char* s) {
    if (strlen(s) != 10) return false;
    if (s[2] != '/' || s[5] != '/') return false;
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit(s[i])) return false;
    int d = stoi(string(s,2)), m = stoi(string(s+3,2)), y = stoi(string(s+6,4));
    return d>=1&&d<=31 && m>=1&&m<=12 && y>=1980&&y<=2015;
}
bool isBlood(const char* s) {
    const char* v[]={"A+","A-","B+","B-","O+","O-","AB+","AB-"};
    for (auto& x:v) if (strcmp(s,x)==0) return true;
    return false;
}
bool isGender(const char* s) {
    string g(s); transform(g.begin(),g.end(),g.begin(),::tolower);
    return g=="male"||g=="female"||g=="other";
}
bool isHostel(const char* s) {
    string h(s); transform(h.begin(),h.end(),h.begin(),::tolower);
    return h=="hosteller"||h=="day scholar";
}

// ══════════════════════════════════════════════════════
//  STUDENT CARD DISPLAY
// ══════════════════════════════════════════════════════

void printCard(const Student& s) {
    printLine('-', 60, CYAN);
    cout << BM << "  | " << RST << BW << BOLD << left << setw(52) << s.name << RST << BM << "|" << RST << "\n";
    printLine('-', 60, CYAN);

    auto row = [](const char* l, const string& v,
                  const char* lc=BC, const char* vc=GREEN) {
        cout << lc << "    " << left << setw(22) << l << ": " << RST << vc << v << RST << "\n";
    };

    cout << BB << BOLD << "  [ Identity ]\n" << RST;
    row("Roll ID",        to_string(s.id));
    row("Admission No",   s.admNo);
    row("Date of Birth",  s.dob);
    row("Age",            to_string(s.age) + " yrs");
    row("Gender",         s.gender);
    row("Blood Group",    s.bloodGroup);

    cout << "\n" << BY << BOLD << "  [ Academic ]\n" << RST;
    row("Department",     s.department);
    row("Year",           "Year " + to_string(s.year));
    row("Section",        s.section);

    // CGPA — color coded
    cout << BC << "    " << left << setw(22) << "CGPA" << ": " << RST;
    if      (s.cgpa >= 8.5) cout << BG;
    else if (s.cgpa >= 7.0) cout << BY;
    else if (s.cgpa >= 5.0) cout << YELLOW;
    else                    cout << BR;
    cout << BOLD << fixed << setprecision(2) << s.cgpa << " / 10.0" << RST << "\n";

    // Attendance — color coded
    cout << BC << "    " << left << setw(22) << "Attendance" << ": " << RST;
    if      (s.attendance >= 85) cout << BG;
    else if (s.attendance >= 75) cout << BY;
    else                         cout << BR;
    cout << BOLD << fixed << setprecision(1) << s.attendance << " %" << RST << "\n";

    cout << "\n" << BM << BOLD << "  [ Contact ]\n" << RST;
    row("Phone",          s.phone);
    row("Email",          s.email);
    row("Address",        s.address);

    cout << "\n" << BG << BOLD << "  [ Guardian ]\n" << RST;
    row("Guardian Name",  s.guardianName);
    row("Guardian Phone", s.guardianPhone);

    cout << "\n" << BC << BOLD << "  [ Residence ]\n" << RST;
    row("Status",         s.hosteller);

    printLine('-', 60, CYAN);
}

// ══════════════════════════════════════════════════════
//  COLLECT ALL DETAILS (shared by Add & Update)
// ══════════════════════════════════════════════════════

void collectDetails(Student& s) {

    cout << "\n" << BB << BOLD << "  --- Identity ---" << RST << "\n\n";
    while (true) { readStr(s.name,60,"Full Name"); if (isAlphaSpace(s.name)) break; msgErr("Letters and spaces only."); }
    while (true) { readStr(s.dob,12,"Date of Birth (DD/MM/YYYY)"); if (isDOB(s.dob)) break; msgErr("Format DD/MM/YYYY | Year: 1980-2015"); }
    readInt(s.age, 15, 40, "Age (15-40)");
    while (true) { readStr(s.gender,12,"Gender (Male/Female/Other)"); if (isGender(s.gender)) break; msgErr("Enter: Male, Female, or Other."); }
    s.gender[0]=toupper(s.gender[0]);
    for (int i=1;s.gender[i];i++) s.gender[i]=tolower(s.gender[i]);
    while (true) {
        readStr(s.bloodGroup,6,"Blood Group (A+/B-/O+/AB+...)");
        for (int i=0;s.bloodGroup[i];i++) s.bloodGroup[i]=toupper(s.bloodGroup[i]);
        if (isBlood(s.bloodGroup)) break;
        msgErr("Valid: A+  A-  B+  B-  O+  O-  AB+  AB-");
    }

    cout << "\n" << BY << BOLD << "  --- Academic ---" << RST << "\n\n";
    while (true) { readStr(s.department,50,"Department"); if (isAlphaSpace(s.department)) break; msgErr("Letters and spaces only."); }
    readInt(s.year, 1, 4, "Year (1-4)");
    while (true) {
        readStr(s.section,5,"Section (A/B/C...)");
        if (isalpha(s.section[0]) && strlen(s.section)==1) break;
        msgErr("Single letter only (A, B, C...).");
    }
    s.section[0]=toupper(s.section[0]);
    readFloat(s.cgpa,       0.0f, 10.0f,  "CGPA (0.0 - 10.0)");
    readFloat(s.attendance, 0.0f, 100.0f, "Attendance % (0 - 100)");

    cout << "\n" << BM << BOLD << "  --- Contact ---" << RST << "\n\n";
    while (true) { readStr(s.phone,15,"Phone No (10 digits)"); if (isPhone(s.phone)) break; msgErr("Exactly 10 digits, no spaces."); }
    while (true) { readStr(s.email,70,"Email ID"); if (isEmail(s.email)) break; msgErr("Enter a valid email (name@domain.com)."); }
    while (true) { readStr(s.address,120,"Address"); if (strlen(s.address)>=5) break; msgErr("Minimum 5 characters required."); }

    cout << "\n" << BG << BOLD << "  --- Guardian ---" << RST << "\n\n";
    while (true) { readStr(s.guardianName,60,"Guardian Name"); if (isAlphaSpace(s.guardianName)) break; msgErr("Letters and spaces only."); }
    while (true) { readStr(s.guardianPhone,15,"Guardian Phone (10 digits)"); if (isPhone(s.guardianPhone)) break; msgErr("Exactly 10 digits, no spaces."); }

    cout << "\n" << BC << BOLD << "  --- Residence ---" << RST << "\n\n";
    while (true) {
        readStr(s.hosteller,15,"Status (Hosteller / Day Scholar)");
        if (isHostel(s.hosteller)) break;
        msgErr("Enter: Hosteller  or  Day Scholar");
    }
    s.hosteller[0]=toupper(s.hosteller[0]);
    for (int i=1;s.hosteller[i];i++) s.hosteller[i]=tolower(s.hosteller[i]);
}

// ══════════════════════════════════════════════════════
//  1. ADD STUDENT
//  — Appends record to .dat, records offset in .idx
// ══════════════════════════════════════════════════════

void addStudent() {
    printHeader("  +   ADD NEW STUDENT RECORD");

    Student s; memset(&s, 0, sizeof(s));

    // Roll ID with duplicate check via index
    while (true) {
        cout << BC << "  > " << RST << BOLD << left << setw(28) << "Roll ID" << ": " << RST << GREEN;
        if (!(cin >> s.id) || s.id <= 0) {
            flushIn(); cout << RST;
            msgErr("Roll ID must be a positive integer."); continue;
        }
        flushIn(); cout << RST;
        if (exists(s.id)) { msgErr("Roll ID " + to_string(s.id) + " already exists."); continue; }
        break;
    }

    cout << "\n";
    readStr(s.admNo, 20, "Admission Number");
    collectDetails(s);

    // Open .dat for appending; record the offset BEFORE writing
    ofstream datFile(DAT_FILE, ios::binary | ios::app);
    if (!datFile) { msgErr("Cannot open data file."); pauseScreen(); return; }

    long offset = static_cast<long>(datFile.tellp()); // offset where this record will land
    datFile.write(reinterpret_cast<char*>(&s), sizeof(Student));
    datFile.close();

    // Add {id, offset} to index
    appendIndex(s.id, offset);

    cout << "\n"; printCard(s);
    msgOk("Student record added successfully!");
    pauseScreen();
}

// ══════════════════════════════════════════════════════
//  2. SEARCH & DISPLAY ONE STUDENT
//  — Uses index to seek directly; O(1) file access
// ══════════════════════════════════════════════════════

void searchStudent() {
    printHeader("  @   SEARCH STUDENT BY ROLL ID");

    int sid;
    cout << BC << "  > " << RST << BOLD << left << setw(28) << "Enter Roll ID" << ": " << RST << GREEN;
    if (!(cin >> sid) || sid <= 0) { flushIn(); cout << RST; msgErr("Invalid Roll ID."); pauseScreen(); return; }
    flushIn(); cout << RST;

    long offset = findOffset(sid);
    if (offset == -1L) {
        msgErr("No student found with Roll ID " + to_string(sid) + ".");
        pauseScreen(); return;
    }

    // Seek directly to the record using the index offset
    ifstream datFile(DAT_FILE, ios::binary);
    if (!datFile) { msgErr("Cannot open data file."); pauseScreen(); return; }

    datFile.seekg(offset);
    Student s;
    datFile.read(reinterpret_cast<char*>(&s), sizeof(Student));
    datFile.close();

    cout << "\n"; printCard(s);
    pauseScreen();
}

// ══════════════════════════════════════════════════════
//  3. UPDATE STUDENT
//  — Index gives offset → seekp directly → overwrite
// ══════════════════════════════════════════════════════

void updateStudent() {
    printHeader("  ~   UPDATE STUDENT RECORD");

    int sid;
    cout << BY << "  > " << RST << BOLD << left << setw(28) << "Enter Roll ID to update" << ": " << RST << GREEN;
    if (!(cin >> sid) || sid <= 0) { flushIn(); cout << RST; msgErr("Invalid Roll ID."); pauseScreen(); return; }
    flushIn(); cout << RST;

    long offset = findOffset(sid);
    if (offset == -1L) {
        msgErr("No student with Roll ID " + to_string(sid) + ".");
        pauseScreen(); return;
    }

    // Show current record — seek directly
    {
        ifstream f(DAT_FILE, ios::binary);
        f.seekg(offset);
        Student tmp; f.read(reinterpret_cast<char*>(&tmp), sizeof(Student)); f.close();
        cout << "\n" << BW << BOLD << "  Current Record:\n" << RST;
        printCard(tmp);
    }

    cout << "\n" << BW << BOLD << "  Enter Updated Details:\n" << RST;

    Student s; memset(&s, 0, sizeof(s));
    s.id = sid;

    // Keep original admission number
    {
        ifstream f(DAT_FILE, ios::binary);
        f.seekg(offset);
        Student orig; f.read(reinterpret_cast<char*>(&orig), sizeof(Student)); f.close();
        strncpy(s.admNo, orig.admNo, 20);
    }

    collectDetails(s);

    // Seek directly to offset and overwrite — no full file rewrite
    fstream datFile(DAT_FILE, ios::binary | ios::in | ios::out);
    if (!datFile) { msgErr("Cannot open data file."); pauseScreen(); return; }
    datFile.seekp(offset);
    datFile.write(reinterpret_cast<char*>(&s), sizeof(Student));
    datFile.close();

    // Index offset stays the same — no index update needed
    cout << "\n"; printCard(s);
    msgOk("Student record updated successfully!");
    pauseScreen();
}

// ══════════════════════════════════════════════════════
//  4. DELETE STUDENT
//  — Temp-file swap for .dat; rebuild .idx without entry
// ══════════════════════════════════════════════════════

void deleteStudent() {
    printHeader("  X   DELETE STUDENT RECORD");

    int sid;
    cout << BR << "  > " << RST << BOLD << left << setw(28) << "Enter Roll ID to delete" << ": " << RST << GREEN;
    if (!(cin >> sid) || sid <= 0) { flushIn(); cout << RST; msgErr("Invalid Roll ID."); pauseScreen(); return; }
    flushIn(); cout << RST;

    long offset = findOffset(sid);
    if (offset == -1L) {
        msgErr("No student with Roll ID " + to_string(sid) + ".");
        pauseScreen(); return;
    }

    // Show record before deleting
    {
        ifstream f(DAT_FILE, ios::binary);
        f.seekg(offset);
        Student tmp; f.read(reinterpret_cast<char*>(&tmp), sizeof(Student)); f.close();
        cout << "\n"; printCard(tmp);
    }

    cout << "\n" << BGRG << BW << BOLD
         << "  Confirm delete? This cannot be undone. (y/n): " << RST << " " << YELLOW;
    char c; cin >> c; flushIn(); cout << RST;
    if (tolower(c) != 'y') { msgInfo("Deletion cancelled."); pauseScreen(); return; }

    // Rebuild .dat without the deleted record
    ifstream in(DAT_FILE, ios::binary);
    ofstream tmp("_tmp_.dat", ios::binary);
    if (!in || !tmp) { msgErr("File operation failed."); pauseScreen(); return; }

    // Rebuild index in parallel as we write the temp file
    vector<IndexEntry> newIdx;
    Student s;
    while (in.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id != sid) {
            long newOffset = static_cast<long>(tmp.tellp());
            tmp.write(reinterpret_cast<char*>(&s), sizeof(Student));
            newIdx.push_back({s.id, newOffset});
        }
    }
    in.close(); tmp.close();

    remove(DAT_FILE.c_str());
    rename("_tmp_.dat", DAT_FILE.c_str());

    // Save the rebuilt index
    saveIndex(newIdx);

    msgOk("Student record deleted successfully!");
    pauseScreen();
}

// ══════════════════════════════════════════════════════
//  MAIN MENU
// ══════════════════════════════════════════════════════

void showMenu() {
    clearScreen();
    cout << "\n";
    printLine('=', 50, BC);
    cout << BGBL << BW << BOLD
         << "          STUDENT MANAGEMENT SYSTEM           "
         << RST << "\n";
    printLine('=', 50, BC);
    cout << "\n";
    cout << "    " << BGNG << BW << " 1 " << RST << "  " << BW << " Add New Student\n"        << RST;
    cout << "    " << BB   << " 2 " << RST << "  " << BW << " Display a Student by Roll ID\n"    << RST;
    cout << "    " << BY   << " 3 " << RST << "  " << BW << " Update Student Record\n"        << RST;
    cout << "    " << BGRG << BW << " 4 " << RST << "  " << BW << " Delete Student Record\n"  << RST;
    cout << "    " << DIM  << " 5 " << RST << "  " << DIM<< " Exit\n"                         << RST;
    cout << "\n";
    printLine('=', 50, BC);
    cout << "\n" << BC << "    Choice (1-5): " << RST << BOLD << GREEN;
}

int main() {
    int ch;
    do {
        showMenu();
        if (!(cin >> ch)) { flushIn(); cout << RST; continue; }
        flushIn(); cout << RST;
        switch (ch) {
            case 1: addStudent();    break;
            case 2: searchStudent(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5:
                clearScreen();
                cout << "\n  " << BGNG << BW << BOLD << " Thankyou! " << RST << "\n\n";
                break;
            default:
                msgErr("Invalid choice. Enter 1 to 5.");
                pauseScreen();
        }
    } while (ch != 5);

    return 0;
}
