#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <vector>
#include <limits>

using namespace std;

class LoggerStrategy {
public:
    virtual ~LoggerStrategy() = default;
    virtual void write(const string& message) = 0;
    virtual string get_name() const = 0;
};

// 1. Console output
class ConsoleLogger : public LoggerStrategy {
public:
    void write(const string& message) override {
        cout << message << endl;
    }
    
    string get_name() const override {
        return "Console Logger";
    }
};

// 2. Simple file logger
class SimpleFileLogger : public LoggerStrategy {
private:
    ofstream file;
    string filename;
    
public:
    explicit SimpleFileLogger(const string& filename)
        : filename(filename), file(filename, ios::app)
    {
        if (!file.is_open()) {
            cerr << "Error opening file: " << filename << endl;
        }
    }
    
    ~SimpleFileLogger() override {
        if (file.is_open()) {
            file.close();
        }
    }
    
    void write(const string& message) override {
        if (file.is_open()) {
            file << message << '\n';
            file.flush();
        }
    }
    
    string get_name() const override {
        return "Simple File Logger (file: " + filename + ")";
    }
};

// 3. File logger with timestamp
class TimedFileLogger : public LoggerStrategy {
private:
    ofstream file;
    string filename;
    
    string get_current_time() {
        auto now = chrono::system_clock::now();
        auto time = chrono::system_clock::to_time_t(now);
        
        stringstream ss;
        ss << put_time(localtime(&time), "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }
    
public:
    explicit TimedFileLogger(const string& filename)
        : filename(filename), file(filename, ios::app)
    {
        if (!file.is_open()) {
            cerr << "Error opening file: " << filename << endl;
        }
    }
    
    ~TimedFileLogger() override {
        if (file.is_open()) {
            file.close();
        }
    }
    
    void write(const string& message) override {
        if (file.is_open()) {
            file << "[" << get_current_time() << "] " << message << '\n';
            file.flush();
        }
    }
    
    string get_name() const override {
        return "Timed File Logger (file: " + filename + ")";
    }
};

// Main logger class using strategy
class Logger {
private:
    LoggerStrategy* current_strategy = nullptr;
    vector<unique_ptr<LoggerStrategy>> strategies;
    
public:
    Logger() {
        // Initialize with default strategies
        strategies.push_back(make_unique<ConsoleLogger>());
        strategies.push_back(make_unique<SimpleFileLogger>("simple.log"));
        strategies.push_back(make_unique<TimedFileLogger>("timed.log"));
        
        // Set default strategy to console
        current_strategy = strategies[0].get();
    }
    
    void set_strategy(int index) {
        if (index >= 0 && index < static_cast<int>(strategies.size())) {
            current_strategy = strategies[index].get();
            cout << "\nSwitched to: " << current_strategy->get_name() << endl;
        } else {
            cerr << "Invalid strategy index!" << endl;
        }
    }
    
    LoggerStrategy* get_current_strategy() const {
        return current_strategy;
    }
    
    vector<unique_ptr<LoggerStrategy>>& get_strategies() {
        return strategies;
    }
    
    void log_message(const string& message) {
        if (current_strategy) {
            current_strategy->write(message);
        } else {
            cerr << "Logging strategy is not set!\n";
        }
    }
    
    void operator()(const string& message) {
        log_message(message);
    }
    
    void display_menu() {
        cout << "\n=== Logger System Menu ===\n";
        cout << "Current logger: " << (current_strategy ? current_strategy->get_name() : "None") << "\n\n";
        cout << "1. Log a message\n";
        cout << "2. Switch logger strategy\n";
        cout << "3. Add custom file logger\n";
        cout << "4. Display all available loggers\n";
        cout << "5. Test all loggers with sample message\n";
        cout << "6. Clear screen\n";
        cout << "7. Exit\n";
        cout << "==========================\n";
        cout << "Choose option (1-7): ";
    }
    
    void display_strategies() {
        cout << "\n=== Available Loggers ===\n";
        for (size_t i = 0; i < strategies.size(); ++i) {
            cout << i + 1 << ". " << strategies[i]->get_name();
            if (strategies[i].get() == current_strategy) {
                cout << " [CURRENT]";
            }
            cout << endl;
        }
        cout << "=========================\n";
    }
    
    void add_custom_file_logger() {
        string filename;
        int type;
        
        cout << "\n=== Add Custom File Logger ===\n";
        cout << "Enter filename: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, filename);
        
        if (filename.empty()) {
            cout << "Filename cannot be empty!\n";
            return;
        }
        
        cout << "Select logger type:\n";
        cout << "1. Simple file logger\n";
        cout << "2. Timed file logger\n";
        cout << "Choice: ";
        cin >> type;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            return;
        }
        
        if (type == 1) {
            strategies.push_back(make_unique<SimpleFileLogger>(filename));
            cout << "Simple file logger added for file: " << filename << endl;
        } else if (type == 2) {
            strategies.push_back(make_unique<TimedFileLogger>(filename));
            cout << "Timed file logger added for file: " << filename << endl;
        } else {
            cout << "Invalid type selected!\n";
        }
    }
    
    void test_all_loggers() {
        string test_msg = "Test message from automatic test";
        cout << "\n=== Testing All Loggers ===\n";
        
        for (size_t i = 0; i < strategies.size(); ++i) {
            cout << "\nTesting " << strategies[i]->get_name() << ":\n";
            strategies[i]->write(test_msg);
            cout << "Message logged successfully.\n";
        }
        cout << "\nAll loggers tested!\n";
    }
};

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    Logger logger;
    int choice;
    bool running = true;
    
    clear_screen();
    cout << "=== Welcome to Logger System ===\n";
    cout << "A flexible logging system using Strategy pattern\n";
    
    while (running) {
        logger.display_menu();
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number (1-7).\n";
            continue;
        }
        
        switch (choice) {
            case 1: { // Log a message
                string message;
                cout << "Enter message to log: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, message);
                
                if (!message.empty()) {
                    logger.log_message(message);
                    cout << "Message logged successfully using " 
                              << logger.get_current_strategy()->get_name() << endl;
                } else {
                    cout << "Message cannot be empty!\n";
                }
                break;
            }
            
            case 2: { // Switch logger strategy
                logger.display_strategies();
                int strategy_choice;
                cout << "Select logger (1-" << logger.get_strategies().size() << "): ";
                cin >> strategy_choice;
                
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input!\n";
                } else if (strategy_choice >= 1 && strategy_choice <= static_cast<int>(logger.get_strategies().size())) {
                    logger.set_strategy(strategy_choice - 1);
                } else {
                    cout << "Invalid logger number!\n";
                }
                break;
            }
            
            case 3: // Add custom file logger
                logger.add_custom_file_logger();
                break;
                
            case 4: // Display all available loggers
                logger.display_strategies();
                break;
                
            case 5: // Test all loggers
                logger.test_all_loggers();
                break;
                
            case 6: // Clear screen
                clear_screen();
                cout << "=== Welcome to Logger System ===\n";
                cout << "A flexible logging system using Strategy pattern\n";
                break;
                
            case 7: // Exit
                running = false;
                cout << "\nThank you for using Logger System!\n";
                cout << "Log files have been created/updated.\n";
                break;
                
            default:
                cout << "Invalid option! Please choose 1-7.\n";
                break;
        }
        
        // Pause to let user see the output
        if (choice != 6 && choice != 7) {
            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }
    
    return 0;
}