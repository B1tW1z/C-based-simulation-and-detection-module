#include <bits/stdc++.h>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <thread>
#include <nlohmann/json.hpp> // Requires: sudo apt install nlohmann-json3-dev

namespace fs = std::filesystem;
using json = nlohmann::json;
using steady_clock_t = std::chrono::steady_clock;

struct LogEntry {
    std::string timestamp;
    std::string event;
    std::string remediation;
};
static std::vector<LogEntry> g_logs;

std::string currentTimeISO8601() {
    std::time_t now = std::time(nullptr);
    std::tm *ltm = std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(ltm, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}

void addLog(const std::string& event, const std::string& remediation) {
    g_logs.push_back({currentTimeISO8601(), event, remediation});
}

class Logger {
public:
    explicit Logger(const std::string &logFile) {
        file.open(logFile, std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open log file: " + logFile);
        }
    }

    void log(const std::string &message) {
        std::string timestamp = current_time();
        std::string entry = "[" + timestamp + "] " + message;
        std::cout << entry << "\n";
        file << entry << "\n";
    }

    void log_json(const json &j) {
        file << j.dump(4) << "\n";
    }

private:
    std::ofstream file;

    static std::string current_time() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::string s = std::ctime(&t);
        s.pop_back(); 
        return s;
    }
};

class Detector {
public:
    Detector(Logger &logger) : logger(logger) {}

    void record_deletion(const fs::path &file) {
        auto now = steady_clock_t::now();
        deletions.emplace_back(now);
        prune_old(deletions, std::chrono::seconds(5));

        if (deletions.size() >= 3) {
            std::string msg = "Abnormal deletion of backup files detected.";
            std::string rem = "Verify backup integrity, initiate offsite restore.";
            log_alert(msg, rem);
            addLog(msg, rem);
        }
    }

    void record_creation(const fs::path &file) {
        auto now = steady_clock_t::now();
        creations.emplace_back(now);
        prune_old(creations, std::chrono::seconds(5));

        if (creations.size() >= 3) {
            std::string msg = "Mass ransom note creation detected.";
            std::string rem = "Isolate affected machine, block lateral movement.";
            log_alert(msg, rem);
            addLog(msg, rem);
        }
    }

private:
    Logger &logger;
    std::vector<steady_clock_t::time_point> deletions;
    std::vector<steady_clock_t::time_point> creations;

    void log_alert(const std::string &detection, const std::string &remediation) {
        logger.log("[ALERT] " + detection);
        logger.log("[ACTION] Suggested remediation: " + remediation);
    }

    static void prune_old(std::vector<steady_clock_t::time_point> &v, std::chrono::seconds window) {
        auto now = steady_clock_t::now();
        v.erase(std::remove_if(v.begin(), v.end(), [&](const auto &t) {
            return (now - t) > window;
        }), v.end());
    }
};

void exportToJSON(const std::string& filename) {
    json j;
    for (const auto& log : g_logs) {
        j.push_back({
            {"timestamp", log.timestamp},
            {"event", log.event},
            {"remediation", log.remediation}
        });
    }
    std::ofstream out(filename);
    out << j.dump(4);
}

void exportToCSV(const std::string& filename) {
    std::ofstream out(filename);
    out << "timestamp,event,remediation\n";
    for (const auto& log : g_logs) {
        out << log.timestamp << ","
            << log.event << ","
            << log.remediation << "\n";
    }
}

// Task Simulator 
class RansomwareSimulator {
public:
    RansomwareSimulator(Detector &detector, const std::string &rootDir)
        : detector(detector), root(rootDir) {}

    void simulate_backup_deletion() {
        std::cout << "Simulating backup deletion...\n";
        for (int i = 1; i <= 3; ++i) {
            fs::path file = root / ("backup" + std::to_string(i) + ".bak");
            std::ofstream(file) << "dummy backup data\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            fs::remove(file);
            detector.record_deletion(file);
        }
    }

    void simulate_ransom_note_flooding() {
        std::cout << "Simulating ransom note flooding...\n";
        for (int i = 1; i <= 3; ++i) {
            fs::path sub = root / ("subfolder" + std::to_string(i));
            fs::create_directories(sub);
            fs::path note = sub / "README_LOCKED.txt";
            std::ofstream(note) << "Your files are encrypted! Pay ransom.\n";
            detector.record_creation(note);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }

private:
    Detector &detector;
    fs::path root;
};

// Main Function
int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0]
                  << " <setup|backup|ransom|all> <test_directory> [--export json|csv|both]\n";
        return 1;
    }

    std::string mode = argv[1];
    std::string testDir = argv[2];
    fs::create_directories(testDir);

    Logger logger("ransomware_log.txt");
    Detector detector(logger);
    RansomwareSimulator sim(detector, testDir);

    if (mode == "setup") {
        std::cout << "Setting up test environment in: " << testDir << "\n";
        for (int i = 1; i <= 3; ++i) {
            std::ofstream(testDir + "/backup" + std::to_string(i) + ".bak")
                << "dummy backup data\n";
            fs::create_directories(testDir + "/subfolder" + std::to_string(i));
        }
        std::cout << "Setup complete.\n";
    }
    else if (mode == "backup") {
        sim.simulate_backup_deletion();
    }
    else if (mode == "ransom") {
        sim.simulate_ransom_note_flooding();
    }
    else if (mode == "all") {
        sim.simulate_backup_deletion();
        sim.simulate_ransom_note_flooding();
    }
    else {
        std::cerr << "Unknown simulation type.\n";
        return 2;
    }


    if (argc > 3 && std::string(argv[3]) == "--export") {
        std::string format = (argc > 4) ? argv[4] : "both";
        if (format == "json" || format == "both") {
            exportToJSON("logs.json");
            std::cout << "Exported JSON logs to logs.json\n";
        }
        if (format == "csv" || format == "both") {
            exportToCSV("logs.csv");
            std::cout << "Exported CSV logs to logs.csv\n";
        }
    }

    std::cout << "\nOperation completed. Logs saved to ransomware_log.txt\n";
    return 0;
}
