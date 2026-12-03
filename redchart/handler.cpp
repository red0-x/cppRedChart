#include "handler.h"
#include <cctype>

// Utils 

int saferStoi(const std::string& str, const std::string& label = "") {
    try {
        return std::stoi(str);
    } catch (const std::invalid_argument& e) {
        std::cerr << "Invalid argument for stoi (" << label << "): \"" << str << "\"\n";
        throw;
    } catch (const std::out_of_range& e) {
        std::cerr << "Out of range for stoi (" << label << "): \"" << str << "\"\n";
        throw;
    }
}

bool toBool(const std::string& str) {
    std::string s = str;
    for (auto& c : s) c = tolower(c);

    return (s == "true" || s == "True" || s == "1");
}


// Config Handling

bool CfgHandler::load(const std::string&cfgPath){
    std::ifstream red(cfgPath);

    if (!red.is_open()){
        std::cerr << "failed opening " << cfgPath << "." << std::endl;
        return false;
    }

    std::string lnn; 

    while(std::getline(red, lnn)){
        if (lnn.empty() || lnn[0] == '#') continue;
        
        std::istringstream iss(lnn);
        std::string key, vlu;
        if (std::getline(iss, key, '=') && std::getline(iss, vlu)){
            cfg[key] = vlu;
        }
    };
    red.close();
    return true; 
}

std::string CfgHandler::getStr(const std::string&ky, const std::string&fallback) const{
 auto it = cfg.find(ky);
//  val = it->second;
//  return it != cfg.end() ? val: fallback;

//handle safely 
 if (it != cfg.end()) {
    return it->second;
 }
 return fallback;
}

void CfgHandler::set(const std::string&ky, const std::string&val){
    cfg[ky] = val;
}

bool CfgHandler::save(const std::string&cfgPath) const{
    std::ifstream in(cfgPath);
    std::vector<std::string> lines;
    std::unordered_map<std::string,bool> written;
    if (in.is_open()){
        std::string lnn;
        while(std::getline(in, lnn)){
            if (lnn.empty() || lnn[0] == '#'){
                lines.push_back(lnn);
                continue;
            }
            auto eq = lnn.find('=');
            if (eq == std::string::npos){
                lines.push_back(lnn);
                continue;
            }
            std::string key = lnn.substr(0, eq);
            auto it = cfg.find(key);
            if (it != cfg.end()){
                lines.push_back(key + "=" + it->second);
                written[key] = true;
            } else {
                lines.push_back(lnn);
            }
        }
        in.close();
    }
    for (const auto& [k,v] : cfg){
        if (!written[k]) lines.push_back(k + "=" + v);
    }
    std::ofstream out(cfgPath);
    if (!out.is_open()){
        std::cerr << "failed writing " << cfgPath << "." << std::endl;
        return false;
    }
    for (const auto& l : lines) out << l << '\n';
    out.close();
    return true;
}

bool CfgHandler::getBool(const std::string&ky, const bool&fallback) const{
 auto it = cfg.find(ky);

 bool val; 
 //converts string value to bool
 if (it != cfg.end()) {
    val = (it->second == "true" || it->second == "1" || it->second == "yes");
    return val;
 }

 return fallback;

}

// Csv Handling

// Returns false (and leaves Chart untouched) when the row is malformed.
bool parseLine(const std::string& line, std::unordered_map<Time, Candlestick>& Chart, int lines) {
    // yes i vibecoded this beacuse it works.
    //thank you mr. gpt :)

    std::istringstream iss(line);

    try {
        // Parse date
        std::string datetime;
        iss >> datetime;  // 2025-04-15
        std::istringstream dateStream(datetime);
        std::string yearStr, monthStr, dayStr;
        std::getline(dateStream, yearStr, '-');
        std::getline(dateStream, monthStr, '-');
        std::getline(dateStream, dayStr, '-');

        int year = saferStoi(yearStr, "year");
        int month = saferStoi(monthStr, "month");
        int day = saferStoi(dayStr, "day");

        // Parse time
        std::string timeStr;
        iss >> timeStr;  // 04:56:00
        std::istringstream timeStream(timeStr);
        std::string hourStr, minStr, secStr;
        std::getline(timeStream, hourStr, ':');
        std::getline(timeStream, minStr, ':');
        std::getline(timeStream, secStr, ':');

        int hour = saferStoi(hourStr, "hour");
        int minute = saferStoi(minStr, "minute");
        int second = saferStoi(secStr, "second");

        // Parse OHLCV data
        double open = 0, high = 0, low = 0, close = 0, volume = 0;
        if (!(iss >> open >> high >> low >> close >> volume)) {
            std::cerr << "#" << lines << " skipped: missing or non-numeric OHLCV: \"" << line << "\"\n";
            return false;
        }

        Time t { year, month, day, hour, minute, second };
        Candlestick c { open, high, low, close, volume };
        Chart[t] = c;
        return true;
    } catch (const std::exception&) {
        std::cerr << "#" << lines << " skipped: bad date/time: \"" << line << "\"\n";
        return false;
    }
}


bool CsvHandler::load(const std::string&csvPath){
    std::ifstream red0xx(csvPath);

    if (!red0xx.is_open()){
        std::cerr << "failed opening " << csvPath << "." << std::endl;
        return false;
    }

    // Parse into a fresh map so switching files never merges old candles.
    std::unordered_map<Time, Candlestick> fresh;
    std::string lnn;
    int lines = 0, skipped = 0;
    while(std::getline(red0xx, lnn)){
        if (!lnn.empty() && lnn.back() == '\r') lnn.pop_back();
        if (lnn.empty()) continue;
        lines += 1;
        // Header and description lines do not start with a digit (data rows
        // start with the year), so skip them by content, not by position.
        if (!std::isdigit(static_cast<unsigned char>(lnn[0]))) continue;
        if (!parseLine(lnn, fresh, lines)) skipped += 1;
    };
    red0xx.close();

    Chart.swap(fresh);
    std::cout << "Parsed " << Chart.size() << " candles from " << csvPath;
    if (skipped) std::cout << " (" << skipped << " bad rows skipped)";
    std::cout << std::endl;
    return true;
}
