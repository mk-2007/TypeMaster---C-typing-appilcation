#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>

#include <windows.h>
#include <conio.h>

void sleepMs(int ms) { Sleep(ms); }
int  readChar()      { return _getch(); }

using namespace std;

namespace Color {
    const string RESET          = "\033[0m";
    const string BOLD           = "\033[1m"; 
	   const string DIM            = "\033[2m";
    const string BRIGHT_RED     = "\033[91m";
    const string BRIGHT_GREEN   = "\033[92m";
    const string BRIGHT_YELLOW  = "\033[93m";
    const string BRIGHT_CYAN    = "\033[96m";
    const string BRIGHT_WHITE   = "\033[97m";
    const string BRIGHT_MAGENTA = "\033[95m";
    const string BG_BLACK       = "\033[40m";
}

const int EASY   = 0;
const int MEDIUM = 1;
const int HARD   = 2;

const int TIMED = 0;
const int WORDS = 1;


class TestResult {
	public: 
    string mode;
    int    wpm;
    int    accuracy;
    int    mistakes;
    int    testNumber;
    
    TestResult() : mode(""), wpm(0), accuracy(0), mistakes(0), testNumber(0){
	}
};

class Achievement {
	public:
    string name;
    string description;
    bool   unlocked;
    Achievement() : name(""), description(""), unlocked(false){
	}
};

class User {
private:
    string username;
    string password;
    int    totalTests;
    int    bestWPM;
    int    bestAccuracy;
    TestResult  history[10];
    int         historyCount;
    Achievement achievements[10];
    int         achievementCount;

    void initAchievements() {
        achievementCount = 10;
        achievements[0].name = "Speed Demon";      achievements[0].description = "Reach 60 WPM";               achievements[0].unlocked = false;
        achievements[1].name = "Lightning Fast";   achievements[1].description = "Reach 80 WPM";               achievements[1].unlocked = false;
        achievements[2].name = "Sonic Typist";     achievements[2].description = "Reach 100 WPM";              achievements[2].unlocked = false;
        achievements[3].name = "Perfectionist";    achievements[3].description = "Get 100% accuracy";          achievements[3].unlocked = false;
        achievements[4].name = "Sharp Shooter";    achievements[4].description = "Get 95%+ accuracy";          achievements[4].unlocked = false;
        achievements[5].name = "Dedicated";        achievements[5].description = "Complete 5 tests";           achievements[5].unlocked = false;
        achievements[6].name = "Veteran";          achievements[6].description = "Complete 20 tests";          achievements[6].unlocked = false;
        achievements[7].name = "Hard Mode";        achievements[7].description = "Complete a Hard level test"; achievements[7].unlocked = false;
        achievements[8].name = "Flawless";         achievements[8].description = "Finish with 0 mistakes";     achievements[8].unlocked = false;
        achievements[9].name = "Centurion";        achievements[9].description = "Complete 100 tests";         achievements[9].unlocked = false;
    }

public:
    User() : username(""), password(""), totalTests(0),
             bestWPM(0), bestAccuracy(0), historyCount(0) {
       		 initAchievements();
    }

    User(string uname, string pwd)
        : username(uname), password(pwd), totalTests(0),
          bestWPM(0), bestAccuracy(0), historyCount(0) {
        initAchievements();
    }

    // Getters
    string getUsername()        const { return username; }
    string getPassword()        const { return password; }
    int    getTotalTests()      const { return totalTests; }
    int    getBestWPM()         const { return bestWPM; }
    int    getBestAccuracy()    const { return bestAccuracy; }
    int    getHistoryCount()    const { return historyCount; }
    int    getAchievementCount()const { return achievementCount; }
    TestResult  getHistory(int i)     const { return history[i]; }
    Achievement getAchievement(int i) const { return achievements[i]; }

    // Setters
    void setUsername(string u) { username = u; }
    void setPassword(string p) { password = p; }
    void setBestWPM(int w)     { bestWPM  = w; }
    void setBestAccuracy(int a){ bestAccuracy = a; }
    void setTotalTests(int t)  { totalTests  = t; }
    void setHistoryCount(int c){ historyCount = c; }
    void setHistory(int i, TestResult r) { history[i] = r; }
    void setAchievementUnlocked(int i, bool val) { achievements[i].unlocked = val; }

    void addResult(TestResult r) {
        totalTests++;
        r.testNumber = totalTests;
        if (r.wpm      > bestWPM)      bestWPM      = r.wpm;
        if (r.accuracy > bestAccuracy) bestAccuracy = r.accuracy;

        for (int i = 9; i > 0; i--)
            history[i] = history[i - 1];
        history[0] = r;
        if (historyCount < 10) historyCount++;

        checkAchievements(r);
    }

    void checkAchievements(TestResult r) {
        if (bestWPM >= 60)       achievements[0].unlocked = true;
        if (bestWPM >= 80)       achievements[1].unlocked = true;
        if (bestWPM >= 100)      achievements[2].unlocked = true;
        if (bestAccuracy >= 100) achievements[3].unlocked = true;
        if (bestAccuracy >= 95)  achievements[4].unlocked = true;
        if (totalTests >= 5)     achievements[5].unlocked = true;
        if (totalTests >= 20)    achievements[6].unlocked = true;
        if (totalTests >= 100)   achievements[9].unlocked = true;
        if (r.mode.find("hard") != string::npos) achievements[7].unlocked = true;
        if (r.mistakes == 0 && r.wpm > 0)        achievements[8].unlocked = true;
    }

    int getUnlockedCount() const {
        int count = 0;
        for (int i = 0; i < achievementCount; i++)
            if (achievements[i].unlocked) count++;
        return count;
    }
};

// =============================================================
//  CLASS: AuthManager  (File I/O - Week 13)
// =============================================================
class AuthManager {
private:
    User   users[50];
    int    userCount;
    int    currentIndex;

   void loadUsers() {
    ifstream file("User Data.txt");
    if (!file.is_open()) return;

    userCount = 0;
    string line;

    while (getline(file, line) && userCount < 50) {
        if (line == "--- USERS ---") {

            // skip serial number line
            getline(file, line);

            string uname, pwd;
            int total, bwpm, bacc, hcount;

            // read username — take everything after "User Name: "
            getline(file, line);
            uname = line.substr(11);

            // read password — take everything after "Password:  "
            getline(file, line);
            pwd = line.substr(11);

            // read stats line
            getline(file, line);
            // parse each number after its label
            int p1 = line.find("Total Tests: ")  + 13;
            int p2 = line.find("Best WPM: ")     + 10;
            int p3 = line.find("Best Accuracy: ")+ 15;
            int p4 = line.find("History Count: ")+ 15;
            total  = atoi(line.substr(p1).c_str());
            bwpm   = atoi(line.substr(p2).c_str());
            bacc   = atoi(line.substr(p3).c_str());
            hcount = atoi(line.substr(p4).c_str());

            User u(uname, pwd);
            u.setTotalTests(total);
            u.setBestWPM(bwpm);
            u.setBestAccuracy(bacc);
            u.setHistoryCount(hcount);

            // skip "--- Tests ----" line
            getline(file, line);

            for (int i = 0; i < hcount && i < 10; i++) {
                TestResult r;

                // "Test No: 1 | Mode: timed-60s-easy"
                getline(file, line);
                int tp = line.find("Test No: ") + 9;
                int mp = line.find("Mode: ")    + 6;
                r.testNumber = atoi(line.substr(tp).c_str());
                r.mode       = line.substr(mp);

                // "WPM: 45 | Accuracy: 88 | Mistakes: 3"
                getline(file, line);
                int wp = line.find("WPM: ")      + 5;
                int ap = line.find("Accuracy: ") + 10;
                int ep = line.find("Mistakes: ") + 10;
                r.wpm      = atoi(line.substr(wp).c_str());
                r.accuracy = atoi(line.substr(ap).c_str());
                r.mistakes = atoi(line.substr(ep).c_str());

                u.setHistory(i, r);

                // skip blank line between tests
                getline(file, line);
            }

            // re-derive achievements from loaded stats
            if (hcount > 0)
                u.checkAchievements(u.getHistory(0));

            users[userCount] = u;
            userCount++;
        }
    }
    file.close();
}

    void saveUsers() {
        ofstream file("User Data.txt");
        if (!file.is_open()) return;

        for (int i = 0; i < userCount; i++) {
            file << "--- USERS ---"<<"\n";
            file<<i+1<<"\n";
            file <<"User Name: "<<users[i].getUsername() << "\n";
            file <<"Password:  "<<users[i].getPassword() << "\n";
            file <<"Total Tests: "<<users[i].getTotalTests() << " | "
                 <<"Best WPM: "<<users[i].getBestWPM()  << " | "
                 <<"Best Accuracy: "<<users[i].getBestAccuracy()  << " | "
                 <<"History Count: "<< users[i].getHistoryCount() << "\n";
			file<<"		--- Tests ----		"<<"\n";
            for (int j = 0; j < users[i].getHistoryCount(); j++) {
                TestResult r = users[i].getHistory(j);
                file <<"Test No: "<<r.testNumber << " | Mode: "<<r.mode << "\n";
				file <<"WPM: "<<r.wpm << " | "
                     <<"Accuracy: "<<r.accuracy << " | " <<"Mistakes: "<< r.mistakes << "\n";
            	file<<"\n";
			}
            file << "\n\n\n";
        }
        file.close();
    }

    bool userExists(string uname) {
        for (int i = 0; i < userCount; i++)
            if (users[i].getUsername() == uname) return true;
        return false;
    }

public:
    AuthManager()
        : userCount(0), currentIndex(-1) {
        loadUsers();
    }

    ~AuthManager() { saveUsers(); }

    bool registerUser(string uname, string pwd) {
        if ((int)uname.size() < 3 || (int)pwd.size() < 4) return false;
        if (userExists(uname) || userCount >= 50) return false;
        users[userCount] = User(uname, pwd);
        userCount++;
        saveUsers();
        return true;
    }

    bool loginUser(string uname, string pwd) {
        for (int i = 0; i < userCount; i++) {
            if (users[i].getUsername() == uname &&
                users[i].getPassword() == pwd) {
                currentIndex = i;
                return true;
            }
        }
        return false;
    }

    void logoutUser()      { if (currentIndex >= 0) { saveUsers(); currentIndex = -1; } }
    void saveCurrentUser() { saveUsers(); }
    bool isLoggedIn()      const { return currentIndex >= 0; }
    User* getCurrentUser() { if (currentIndex < 0) return NULL; return &users[currentIndex]; }
};

// =============================================================
//  CLASS: TextBank  (hardcoded passages)
// =============================================================
class TextBank {
private:
    string easy[6];
    string medium[6];
    string hard[6];

public:
    TextBank() {
        srand((unsigned int)time(NULL));

        easy[0] = "The sun rose slowly over the hills. Birds began to sing their morning songs. A gentle breeze moved through the tall trees. The world felt calm and full of hope.";
        easy[1] = "She picked up her book and sat by the window. The rain fell softly outside. She could hear the drops hit the glass. It was a perfect day to read and think.";
        easy[2] = "He walked down the quiet street and smiled at strangers. The air was fresh after the rain. Children played in the park nearby. Everything felt simple and good that day.";
        easy[3] = "The cat sat on the warm step in the sun. It stretched its legs and closed its eyes. A dog barked far away down the street. The cat did not move and kept on sleeping.";
        easy[4] = "Learning to type fast takes time and patience every day. Start slow and focus on hitting the right keys. Speed will come naturally with consistent practice over time.";
        easy[5] = "The old library was full of wonderful and interesting books. Dust floated slowly in strips of golden sunlight. A young boy pulled a heavy book off the wooden shelf.";

        medium[0] = "Object-oriented programming organizes software around objects rather than functions. Each object contains data in fields and code in methods. The four pillars of OOP are encapsulation, abstraction, inheritance, and polymorphism.";
        medium[1] = "The digital revolution has transformed every aspect of modern human society. Computers now handle tasks that once required entire teams of specialists. Artificial intelligence is beginning to write code and compose music.";
        medium[2] = "Typing speed is measured in words per minute where one word equals five characters. Most office workers type between forty and sixty words per minute on average. Regular deliberate practice is the most effective way to improve your speed.";
        medium[3] = "A good programmer is not necessarily the one who knows the most syntax and keywords. A great developer understands how to break large problems into smaller ones. They write clean readable code that other developers can easily understand.";
        medium[4] = "Karachi is one of the largest and most vibrant cities in the entire world today. It is a city of contrasts where modern skyscrapers stand next to old neighborhoods. Street food and rich culture make it truly unforgettable.";
        medium[5] = "Encapsulation means bundling data and the methods that operate on it inside one class. Private members cannot be accessed from outside the class boundary. Public getter and setter functions provide controlled access to the internal state.";

        hard[0] = "Polymorphism in C++ is achieved through virtual functions and function overloading. When a derived class overrides a virtual method the correct version is called at runtime. This mechanism known as dynamic dispatch is fundamental to flexible software architecture.";
        hard[1] = "The standard library provides powerful containers like arrays and strings for data storage. Inheritance allows derived classes to reuse the properties and methods of a base class. This promotes code reuse and reduces duplication across large software projects.";
        hard[2] = "Exception handling in C++ follows the throw try and catch paradigm in a rigorous manner. When an exception is thrown the runtime looks for a matching catch handler to recover. Proper error handling makes software robust and prevents unexpected crashes.";
        hard[3] = "The diamond problem arises in multiple inheritance when two base classes share a common ancestor. Virtual inheritance resolves the ambiguity by ensuring only one copy of the base exists. Understanding these nuances is critical when designing complex class hierarchies.";
        hard[4] = "Abstract base classes define pure virtual functions that all derived classes must implement. This mechanism enforces a strict contract ensuring all subclasses provide required behavior. In C++ a class becomes abstract the moment it contains one pure virtual function.";
        hard[5] = "Static member functions belong to the class itself rather than to any specific object. They can be called without creating an instance using the scope resolution operator. Static members are shared across all objects of the same class.";
    }

    string getRandomText(int d) {
        int idx = rand() % 6;
        if (d == EASY)   return easy[idx];
        if (d == MEDIUM) return medium[idx];
        return hard[idx];
    }

    string getWordsText(int d, int wordCount) {
        string full   = getRandomText(d);
        string result = "";
        int    count  = 0;
        string word   = "";

        for (int i = 0; i <= (int)full.size(); i++) {
            if (i == (int)full.size() || full[i] == ' ') {
                if (word != "") {
                    if (count > 0) result += " ";
                    result += word;
                    count++;
                    word = "";
                    if (count >= wordCount) break;
                }
            } else {
                word += full[i];
            }
        }
        return result;
    }

    string difficultyToString(int d) {
        if (d == EASY)   return "easy";
        if (d == MEDIUM) return "medium";
        return "hard";
    }
};

// =============================================================
//  CLASS: Timer  (Week 4 - static methods)
// =============================================================
class Timer {
private:
    clock_t startTime;
    bool    running;

public:
    Timer() : startTime(0), running(false) {}

    void   start()    { startTime = clock(); running = true; }
    void   stop()     { running = false; }
    bool   isRunning()const { return running; }

    double getElapsed() const {
        return (double)(clock() - startTime) / CLOCKS_PER_SEC;
    }

    static void countdown(int secs) {
        for (int i = secs; i >= 1; i--) {
            cout << "\033[2J\033[H";
            cout << "\n\n\n\n\n";
            string col = (i == 3) ? "\033[91m" : (i == 2) ? "\033[93m" : "\033[92m";
            cout << col << "\033[1m";
            cout << "              +-----------------------+\n";
            cout << "              |      Get Ready!       |\n";
            cout << "              |                       |\n";
            cout << "              |           " << i << "           |\n";
            cout << "              |                       |\n";
            cout << "              +-----------------------+\n";
            cout << "\033[0m";
            cout.flush();
            sleepMs(900);
        }
    }
};

// =============================================================
//  CLASS: ScoreCalculator  (static utility - Week 4)
// =============================================================
class ScoreCalculator {
public:
    static int calculateWPM(string typed, double elapsed) {
        if (elapsed <= 0) return 0;
        int  words  = 0;
        bool inWord = false;
        for (int i = 0; i < (int)typed.size(); i++) {
            if (typed[i] != ' ') { if (!inWord) { words++; inWord = true; } }
            else { inWord = false; }
        }
        return (int)(words / (elapsed / 60.0));
    }

    static int calculateAccuracy(string original, string typed) {
        if (original.size() == 0) return 0;
        int len     = (int)(typed.size() < original.size() ? typed.size() : original.size());
        int correct = 0;
        for (int i = 0; i < len; i++)
            if (original[i] == typed[i]) correct++;
        return (int)((correct / (double)original.size()) * 100.0);
    }

    static int countMistakes(string original, string typed) {
        int mistakes = 0;
        int len = (int)(typed.size() < original.size() ? typed.size() : original.size());
        for (int i = 0; i < len; i++)
            if (original[i] != typed[i]) mistakes++;
        if ((int)typed.size() > (int)original.size())
            mistakes += (int)typed.size() - (int)original.size();
        return mistakes;
    }

    static string getGrade(int acc, int wpm) {
        if (acc >= 98 && wpm >= 80) return "S";
        if (acc >= 95 && wpm >= 60) return "A";
        if (acc >= 90 && wpm >= 45) return "B";
        if (acc >= 80 && wpm >= 30) return "C";
        if (acc >= 70 && wpm >= 20) return "D";
        return "F";
    }

    static string getMessage(int acc, int wpm) {
        if (acc >= 98 && wpm >= 80) return "Outstanding! You are a typing legend!";
        if (acc >= 95 && wpm >= 60) return "Excellent work! Your fingers fly!";
        if (acc >= 90 && wpm >= 45) return "Great job! Keep pushing those limits!";
        if (acc >= 80 && wpm >= 30) return "Good effort! Practice makes perfect.";
        if (acc >= 70)              return "Not bad! Focus on accuracy first.";
        return "Keep practicing! Every expert was once a beginner.";
    }
};

// =============================================================
//  ABSTRACT BASE CLASS: TestConfig  (Week 11)
//  TimedConfig and WordsConfig inherit from this
// =============================================================
class TestConfig {
protected:
    int difficulty;
    string     modeName;
public:
    TestConfig(int d, string name) : difficulty(d), modeName(name) {}
    virtual ~TestConfig() {}

    virtual int    getTimeLimit() const = 0;  // pure virtual
    virtual int    getWordLimit() const = 0;  // pure virtual
    virtual string getLabel()     const = 0;  // pure virtual

    int getDifficulty() const { return difficulty; }
    string     getModeName()   const { return modeName;   }
};

// Derived class 1 - Timed Test (Inheritance - Week 7)
class TimedConfig : public TestConfig {
private:
    int timeLimit;
public:
    TimedConfig(int d, int tl) : TestConfig(d, "timed"), timeLimit(tl) {}
    int    getTimeLimit() const { return timeLimit; }
    int    getWordLimit() const { return 0; }
    string getLabel()     const { return "Timed"; }
};

// Derived class 2 - Word Count Test (Inheritance - Week 7)
class WordsConfig : public TestConfig {
private:
    int wordLimit;
public:
    WordsConfig(int d, int wl) : TestConfig(d, "words"), wordLimit(wl) {}
    int    getTimeLimit() const { return 0; }
    int    getWordLimit() const { return wordLimit; }
    string getLabel()     const { return "Words"; }
};

// =============================================================
//  CLASS: Renderer  (Abstraction - all UI in one place)
// =============================================================
class Renderer {
private:
    static void printCentered(string text, int width = 70) {
        int pad = (width - (int)text.size()) / 2;
        if (pad < 0) pad = 0;
        for (int i = 0; i < pad; i++) cout << " ";
        cout << text << "\n";
    }
    static void printLine(int width = 70) {
        cout << Color::DIM;
        for (int i = 0; i < width; i++) cout << "-";
        cout << Color::RESET << "\n";
    }

public:
    static void cls() { cout << "\033[2J\033[H"; }

    static void showLogo() {
        cout << Color::BRIGHT_CYAN << Color::BOLD;
        cout << "\n";
        cout << "  ####### ##  ## #####  ######         ##   ##  #####  ###### ######  ####### #####  \n";
        cout << "     ##   ##  ## ##  ## ##             ### ### ##   ## ##       ##    ##      ##  ## \n";
        cout << "     ##   ###### #####  #####  ####### ## # ## ####### ######   ##    ####    #####  \n";
        cout << "     ##       ## ##     ##             ##   ## ##   ##     ##   ##    ##      ## ##  \n";
        cout << "     ##   ###### ##     ######         ##   ## ##   ## ######   ##    ####### ##  ## \n";
        cout << Color::RESET << "\n";
    }

    static void showSplash() {
        cls(); showLogo(); printLine(76);
        cout << "\n";
        printCentered(Color::BRIGHT_YELLOW + "OOP Semester Project  |  NUCES-FAST  |  CS-1004" + Color::RESET, 76);
        cout << "\n";
        printCentered(Color::DIM + "Jatin Malani (25k-3054)  |  Mahandar Kumar (25k-0883)" + Color::RESET, 76);
        cout << "\n\n";
        printCentered(Color::BRIGHT_CYAN + "Loading..." + Color::RESET, 76);
        cout.flush();
        sleepMs(1200);
    }

    static void showAuthMenu() {
        cls(); showLogo(); printLine(76);
        cout << "\n";
        cout << "    " << Color::BRIGHT_CYAN  << "[1]" << Color::RESET << "  Login\n\n";
        cout << "    " << Color::BRIGHT_GREEN << "[2]" << Color::RESET << "  Register\n\n";
        cout << "    " << Color::DIM          << "[Q]" << Color::RESET << "  Quit\n\n";
        printLine(76);
        cout << "\n    Choice: ";
    }

    static void showMainMenu(string uname) {
        cls(); showLogo(); printLine(76);
        cout << "\n";
        printCentered(Color::BRIGHT_YELLOW + "Welcome back, " + uname + "!" + Color::RESET, 76);
        cout << "\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[1]" << Color::RESET << "  Practice Mode   -  Unlimited practice, no pressure\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[2]" << Color::RESET << "  Test Mode       -  Timed or Word-count challenge\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[3]" << Color::RESET << "  My Profile      -  View your stats and progress\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[4]" << Color::RESET << "  Achievements    -  See your unlocked achievements\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[5]" << Color::RESET << "  History         -  Last 10 test results\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[6]" << Color::RESET << "  Leaderboard     -  Personal best rankings\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[L]" << Color::RESET << "  Logout          -  Save and logout\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[Q]" << Color::RESET << "  Quit            -  Exit the application\n\n";
        printLine(76);
        cout << "\n    Choice: ";
    }

    static void showModeMenu() {
        cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_YELLOW + "SELECT TEST MODE" + Color::RESET, 76);
        cout << "\n";
        cout << "    " << Color::BRIGHT_CYAN << "[1]" << Color::RESET << "  Timed Test      -  Type as much as possible in a time limit\n\n";
        cout << "    " << Color::BRIGHT_CYAN << "[2]" << Color::RESET << "  Word Count Test -  Complete a fixed number of words\n\n";
        printLine(76);
        cout << "\n    Choice: ";
    }

    static void showDiffMenu() {
        cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_YELLOW + "SELECT DIFFICULTY" + Color::RESET, 76);
        cout << "\n";
        cout << "    " << Color::BRIGHT_GREEN  << "[1] EASY"   << Color::RESET << "    -  Simple everyday sentences\n\n";
        cout << "    " << Color::BRIGHT_YELLOW << "[2] MEDIUM" << Color::RESET << "  -  Technical and descriptive passages\n\n";
        cout << "    " << Color::BRIGHT_RED    << "[3] HARD"   << Color::RESET << "    -  Complex OOP and programming concepts\n\n";
        printLine(76);
        cout << "\n    Choice: ";
    }

    static void showTypingPrompt(string passage, string typed, double timeLeft, int wpm) {
        cout << "\033[H";
        cout << "\n";
        cout << "  " << Color::BG_BLACK << Color::BRIGHT_CYAN << Color::BOLD;
        cout << "  WPM: " << setw(4) << wpm << "   |   ";
        if (timeLeft > 0) cout << "Time Left: " << (int)timeLeft << "s   ";
        else              cout << "Words Mode          ";
        cout << Color::RESET << "\n\n";
        printLine(76);
        cout << "\n  ";

        for (int i = 0; i < (int)passage.size(); i++) {
            if (i < (int)typed.size()) {
                if (typed[i] == passage[i])
                    cout << Color::BRIGHT_GREEN << passage[i] << Color::RESET;
                else
                    cout << Color::BG_BLACK << Color::BRIGHT_RED << passage[i] << Color::RESET;
            } else if (i == (int)typed.size()) {
                cout << Color::BRIGHT_CYAN << "|" << Color::RESET << passage[i];
            } else {
                cout << Color::DIM << passage[i] << Color::RESET;
            }
        }

        cout << "\n\n"; printLine(76);

        int pct    = 0;
        int sofar  = (int)typed.size();
        if ((int)passage.size() > 0) {
            if (sofar > (int)passage.size()) sofar = (int)passage.size();
            pct = sofar * 100 / (int)passage.size();
        }
        int filled = pct * 40 / 100;
        cout << "\n  Progress: [" << Color::BRIGHT_CYAN;
        for (int i = 0; i < filled; i++) cout << "#";
        cout << Color::RESET;
        for (int i = filled; i < 40; i++) cout << ".";
        cout << "] " << pct << "%\n\n";
        cout << "  " << Color::DIM << "Type the passage above. Press ENTER to submit.\n" << Color::RESET;
        cout.flush();
    }

    static void showResults(int wpm, int acc, int mistakes, double elapsed,
                             string grade, string msg, string mode) {
        cls(); cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_WHITE + "RESULTS" + Color::RESET, 76);
        printLine(76); cout << "\n";

        string gc = (grade == "S") ? Color::BRIGHT_CYAN  :
                    (grade == "A") ? Color::BRIGHT_GREEN  :
                    (grade == "B") ? Color::BRIGHT_YELLOW :
                    (grade == "C") ? Color::BRIGHT_YELLOW : Color::BRIGHT_RED;

        cout << gc << Color::BOLD;
        printCentered("+-------------------+", 76);
        printCentered("|   GRADE :   " + grade + "     |", 76);
        printCentered("+-------------------+", 76);
        cout << Color::RESET << "\n\n";

        cout << "    " << Color::DIM << left << setw(16) << "WPM:"
             << Color::RESET << Color::BRIGHT_CYAN    << wpm    << " words/min\n\n";
        cout << "    " << Color::DIM << left << setw(16) << "Accuracy:"
             << Color::RESET << Color::BRIGHT_GREEN   << acc    << "%\n\n";
        cout << "    " << Color::DIM << left << setw(16) << "Mistakes:";
        cout << Color::RESET << (mistakes == 0 ? Color::BRIGHT_GREEN : Color::BRIGHT_RED)
             << mistakes << "\n\n";
        cout << "    " << Color::DIM << left << setw(16) << "Time:"
             << Color::RESET << Color::BRIGHT_YELLOW  << (int)elapsed << " seconds\n\n";
        cout << "    " << Color::DIM << left << setw(16) << "Mode:"
             << Color::RESET << Color::BRIGHT_MAGENTA << mode   << "\n\n";

        printLine(76); cout << "\n";
        printCentered(Color::BRIGHT_WHITE + Color::BOLD + msg + Color::RESET, 76);
        cout << "\n\n"; printLine(76);
        cout << "\n  " << Color::DIM << "Press ENTER to continue..." << Color::RESET;
        cin.ignore();
        cin.get();
    }

    static void showProfile(User* u) {
        cls(); cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_YELLOW + "MY PROFILE" + Color::RESET, 76);
        printLine(76); cout << "\n";
        cout << "    " << Color::DIM << left << setw(20) << "Username:"
             << Color::RESET << Color::BRIGHT_WHITE  << u->getUsername()    << "\n\n";
        cout << "    " << Color::DIM << left << setw(20) << "Total Tests:"
             << Color::RESET << Color::BRIGHT_WHITE  << u->getTotalTests()  << "\n\n";
        cout << "    " << Color::DIM << left << setw(20) << "Best WPM:"
             << Color::RESET << Color::BRIGHT_CYAN   << u->getBestWPM()     << "\n\n";
        cout << "    " << Color::DIM << left << setw(20) << "Best Accuracy:"
             << Color::RESET << Color::BRIGHT_GREEN  << u->getBestAccuracy()<< "%\n\n";
        cout << "    " << Color::DIM << left << setw(20) << "Achievements:"
             << Color::RESET << Color::BRIGHT_YELLOW
             << u->getUnlockedCount() << " / " << u->getAchievementCount() << "\n\n";
        printLine(76);
        pause();
    }

    static void showHistory(User* u) {
        cls(); cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_YELLOW + "RECENT HISTORY" + Color::RESET, 76);
        printLine(76); cout << "\n";

        if (u->getHistoryCount() == 0) {
            printCentered("No tests yet. Start typing!", 76);
            cout << "\n";
        } else {
            cout << Color::DIM << "    "
                 << left << setw(6)  << "#"
                 << setw(10) << "WPM"
                 << setw(12) << "Accuracy"
                 << setw(10) << "Mistakes"
                 << "Mode\n" << Color::RESET;
            printLine(76);
            for (int i = 0; i < u->getHistoryCount(); i++) {
                TestResult r = u->getHistory(i);
                cout << "    "
                     << Color::BRIGHT_CYAN  << left << setw(6)  << (i + 1)
                     << Color::BRIGHT_WHITE << setw(10) << r.wpm
                     << Color::BRIGHT_GREEN << setw(12) << (to_string(r.accuracy) + "%");
                if (r.mistakes == 0)
                    cout << Color::BRIGHT_GREEN << setw(10) << r.mistakes;
                else
                    cout << Color::BRIGHT_RED   << setw(10) << r.mistakes;
                cout << Color::DIM << r.mode << Color::RESET << "\n\n";
            }
        }
        printLine(76);
        pause();
    }

    static void showAchievements(User* u) {
        cls(); cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_YELLOW + "ACHIEVEMENTS" + Color::RESET, 76);
        printLine(76); cout << "\n";
        for (int i = 0; i < u->getAchievementCount(); i++) {
            Achievement a = u->getAchievement(i);
            if (a.unlocked)
                cout << "  " << Color::BRIGHT_GREEN << Color::BOLD << "  [*] " << a.name
                     << Color::RESET << Color::DIM << "  -  " << a.description << Color::RESET << "\n\n";
            else
                cout << "  " << Color::DIM << "  [ ] " << a.name
                     << "  -  " << a.description << Color::RESET << "\n\n";
        }
        printLine(76);
        pause();
    }

    static void showLeaderboard(User* u) {
        cls(); cout << "\n"; printLine(76);
        printCentered(Color::BRIGHT_YELLOW + "PERSONAL LEADERBOARD" + Color::RESET, 76);
        printLine(76); cout << "\n";

        if (u->getHistoryCount() == 0) {
            printCentered("No results yet. Complete a test!", 76);
            cout << "\n";
        } else {
            // Bubble sort by WPM
            TestResult sorted[10];
            int count = u->getHistoryCount();
            for (int i = 0; i < count; i++) sorted[i] = u->getHistory(i);
            for (int i = 0; i < count - 1; i++)
                for (int j = i + 1; j < count; j++)
                    if (sorted[j].wpm > sorted[i].wpm) {
                        TestResult tmp = sorted[i];
                        sorted[i]      = sorted[j];
                        sorted[j]      = tmp;
                    }

            cout << Color::DIM << "    "
                 << left << setw(8) << "Rank" << setw(10) << "WPM"
                 << setw(12) << "Accuracy" << "Mode\n" << Color::RESET;
            printLine(76);
            for (int i = 0; i < count; i++) {
                cout << "    "
                     << Color::BRIGHT_YELLOW << left << setw(8)  << ("#" + to_string(i + 1))
                     << Color::BRIGHT_CYAN   << Color::BOLD << setw(10) << sorted[i].wpm << Color::RESET
                     << Color::BRIGHT_GREEN  << setw(12) << (to_string(sorted[i].accuracy) + "%")
                     << Color::DIM           << sorted[i].mode << Color::RESET << "\n\n";
            }
        }
        printLine(76);
        pause();
    }

    static void success(string m) { cout << "\n  " << Color::BRIGHT_GREEN << Color::BOLD << "[OK] " << m << Color::RESET << "\n"; }
    static void error(string m)   { cout << "\n  " << Color::BRIGHT_RED   << Color::BOLD << "[!]  " << m << Color::RESET << "\n"; }
    static void pause() {
        cout << "\n  " << Color::DIM << "Press ENTER to go back..." << Color::RESET;
        cin.ignore();
        cin.get();
    }
};

// =============================================================
//  CLASS: TypingSession  (Composition - Week 5)
// =============================================================
class TypingSession {
private:
    string     passage;
    string     userInput;
    int        mode;
    int        difficulty;
    int        timeLimit;
    int        wordLimit;
    Timer      timer;
    int        wpm;
    int        accuracy;
    int        mistakes;
    double     elapsed;
    string     grade;
    string     perfMsg;
    string     modeStr;

public:
    TypingSession(int m, int d, TextBank* bank, int tl, int wl)
        : mode(m), difficulty(d), timeLimit(tl), wordLimit(wl),
          wpm(0), accuracy(0), mistakes(0), elapsed(0) {

        if (mode == WORDS)
            passage = bank->getWordsText(d, wl);
        else
            passage = bank->getRandomText(d);

        modeStr = bank->difficultyToString(d);
        if (mode == TIMED)
            modeStr = "timed-" + to_string(tl) + "s-" + modeStr;
        else
            modeStr = "words-" + to_string(wl)  + "-" + modeStr;
    }

    void run() {
        Timer::countdown(3);
        cout << "\033[?25l";
        cout << "\033[2J\033[H";

        timer.start();
        double timeLeft = (mode == TIMED) ? timeLimit : -1;

        while (true) {
            Renderer::showTypingPrompt(passage, userInput, timeLeft, wpm);

            elapsed  = timer.getElapsed();
            timeLeft = (mode == TIMED) ? (timeLimit - elapsed) : -1;
            wpm      = ScoreCalculator::calculateWPM(userInput, elapsed);

            if (mode == TIMED && timeLeft <= 0)                    break;
            if ((int)userInput.size() >= (int)passage.size())      break;

            int ch = readChar();
            if      (ch == 13 || ch == 10)  break;
            else if (ch == 8  || ch == 127) {
                if ((int)userInput.size() > 0)
                    userInput = userInput.substr(0, userInput.size() - 1);
            } else if (ch >= 32 && ch < 127) {
                userInput += (char)ch;
            }
        }

        timer.stop();
        cout << "\033[?25h";

        elapsed  = timer.getElapsed();
        wpm      = ScoreCalculator::calculateWPM(userInput, elapsed);
        accuracy = ScoreCalculator::calculateAccuracy(passage, userInput);
        mistakes = ScoreCalculator::countMistakes(passage, userInput);
        grade    = ScoreCalculator::getGrade(accuracy, wpm);
        perfMsg  = ScoreCalculator::getMessage(accuracy, wpm);
    }

    int    getWPM()      const { return wpm;     }
    int    getAccuracy() const { return accuracy; }
    int    getMistakes() const { return mistakes; }
    double getElapsed()  const { return elapsed;  }
    string getGrade()    const { return grade;    }
    string getPerfMsg()  const { return perfMsg;  }
    string getModeStr()  const { return modeStr;  }
};

// =============================================================
//  CLASS: TypingGame  (Top-level controller - Composition Week 5)
// =============================================================
class TypingGame {
private:
    AuthManager authManager;
    TextBank    textBank;

    bool authFlow() {
        while (true) {
            Renderer::showAuthMenu();
            string ch;
            getline(cin, ch);
            if      (ch == "1") { loginFlow();    if (authManager.isLoggedIn()) return true; }
            else if (ch == "2") { registerFlow(); if (authManager.isLoggedIn()) return true; }
            else if (ch == "q" || ch == "Q") return false;
        }
    }

    void loginFlow() {
        Renderer::cls(); Renderer::showLogo(); cout << "\n";
        string u, p;
        cout << "    " << Color::BRIGHT_WHITE << "Username: " << Color::RESET; getline(cin, u);
        cout << "    " << Color::BRIGHT_WHITE << "Password: " << Color::RESET; getline(cin, p);
        if (authManager.loginUser(u, p)) {
            Renderer::success("Login successful! Welcome back, " + u + ".");
            sleepMs(800);
        } else {
            Renderer::error("Invalid username or password.");
            sleepMs(1000);
        }
    }

    void registerFlow() {
        Renderer::cls(); Renderer::showLogo(); cout << "\n";
        string u, p, c;
        cout << "    " << Color::BRIGHT_WHITE << "Choose Username (min 3 chars): " << Color::RESET; getline(cin, u);
        cout << "    " << Color::BRIGHT_WHITE << "Choose Password (min 4 chars): " << Color::RESET; getline(cin, p);
        cout << "    " << Color::BRIGHT_WHITE << "Confirm Password:              " << Color::RESET; getline(cin, c);
        if (p != c)  { Renderer::error("Passwords do not match.");              sleepMs(1000); return; }
        if (authManager.registerUser(u, p)) {
            authManager.loginUser(u, p);
            Renderer::success("Account created! Logged in as " + u + ".");
            sleepMs(800);
        } else {
            Renderer::error("Username taken or too short. Try again.");
            sleepMs(1000);
        }
    }

    int selectDiff() {
        Renderer::showDiffMenu();
        string ch; getline(cin, ch);
        if (ch == "2") return MEDIUM;
        if (ch == "3") return HARD;
        return EASY;
    }

    int selectMode() {
        Renderer::showModeMenu();
        string ch; getline(cin, ch);
        if (ch == "2") return WORDS;
        return TIMED;
    }

    int selectTime() {
        cout << "\n";
        cout << "    " << Color::BRIGHT_CYAN << "[1]" << Color::RESET << "  30 seconds\n";
        cout << "    " << Color::BRIGHT_CYAN << "[2]" << Color::RESET << "  60 seconds\n";
        cout << "    " << Color::BRIGHT_CYAN << "[3]" << Color::RESET << "  120 seconds\n";
        cout << "\n    Choice: ";
        string ch; getline(cin, ch);
        if (ch == "1") return 30;
        if (ch == "3") return 120;
        return 60;
    }

    int selectWords() {
        cout << "\n";
        cout << "    " << Color::BRIGHT_CYAN << "[1]" << Color::RESET << "  10 words\n";
        cout << "    " << Color::BRIGHT_CYAN << "[2]" << Color::RESET << "  25 words\n";
        cout << "    " << Color::BRIGHT_CYAN << "[3]" << Color::RESET << "  50 words\n";
        cout << "\n    Choice: ";
        string ch; getline(cin, ch);
        if (ch == "1") return 10;
        if (ch == "3") return 50;
        return 25;
    }

    // Uses TestConfig base class pointer - polymorphism (Week 8)
    void runSession(TestConfig* config) {
        int   m  = (config->getTimeLimit() > 0) ? TIMED : WORDS;
        int        tl = config->getTimeLimit();
        int        wl = config->getWordLimit();
        int   d  = config->getDifficulty();

        TypingSession session(m, d, &textBank, tl, wl);
        session.run();

        TestResult r;
        r.mode      = session.getModeStr();
        r.wpm       = session.getWPM();
        r.accuracy  = session.getAccuracy();
        r.mistakes  = session.getMistakes();
        r.testNumber = 0;

        User* u = authManager.getCurrentUser();
        u->addResult(r);
        authManager.saveCurrentUser();

        Renderer::showResults(session.getWPM(), session.getAccuracy(),
                              session.getMistakes(), session.getElapsed(),
                              session.getGrade(), session.getPerfMsg(),
                              session.getModeStr());
        delete config;
    }

    void startPractice() {
        Renderer::cls(); Renderer::showLogo();
        cout << Color::BRIGHT_CYAN << Color::BOLD;
        cout << "\n                       --- PRACTICE MODE ---\n\n" << Color::RESET;
        int d = selectDiff();
        runSession(new WordsConfig(d, 25));
    }

    void startTest() {
        int   m = selectMode();
        int  d = selectDiff();
        TestConfig* config = NULL;
        if (m == TIMED) config = new TimedConfig(d, selectTime());
        else            config = new WordsConfig(d, selectWords());
        runSession(config);
    }

    void mainLoop() {
        while (authManager.isLoggedIn()) {
            User* u = authManager.getCurrentUser();
            Renderer::showMainMenu(u->getUsername());
            string ch; getline(cin, ch);

            if      (ch == "1") startPractice();
            else if (ch == "2") startTest();
            else if (ch == "3") Renderer::showProfile(u);
            else if (ch == "4") Renderer::showAchievements(u);
            else if (ch == "5") Renderer::showHistory(u);
            else if (ch == "6") Renderer::showLeaderboard(u);
            else if (ch == "l" || ch == "L") {
                authManager.logoutUser();
                Renderer::success("Logged out. See you next time!");
                sleepMs(800);
                return;
            } else if (ch == "q" || ch == "Q") {
                authManager.logoutUser();
                exit(0);
            }
        }
    }

public:
    TypingGame() : authManager() {}

    void run() {
        // Enable ANSI colors and UTF-8 in Windows CMD
        HANDLE h    = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD  mode = 0;
        GetConsoleMode(h, &mode);
        SetConsoleMode(h, mode | 0x0004);
        SetConsoleOutputCP(65001);

        Renderer::showSplash();

        while (true) {
            if (!authFlow()) {
                Renderer::cls();
                cout << "\n\n  Thanks for using Type Master. Keep practicing!\n\n";
                break;
            }
            mainLoop();
        }
    }
};

// =============================================================
//  MAIN
// =============================================================
int main() {
    TypingGame game;
    game.run();
    return 0;
}
