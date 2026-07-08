#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <thread>
#include <iomanip>
#include <ctime>
#include <sys/statvfs.h>
#include <cmath>
// #include <sys/sysinfo.h>

using namespace std;
// /proc/meminfo
struct memoryInfo {
    string unit;
    long total;
    long available;
    float usagePer;
    long used;
};

// /proc/diskstats
struct statvfs fs_stats;

struct diskInfo {
    long total;
    long available;
    float usage;
    long used;
    string unit;
};

// /proc/cpuinfo
struct cpuInfo {
    string unit;
    long total;
    long available;
    float usage;
    long used;
};


diskInfo getDisk() {
    int result = statvfs("/", &fs_stats);
    if (result != 0) {
        cout << "Fail to use statvfs" << endl;
    }
    diskInfo disk;

    unsigned long long blockSize = fs_stats.f_frsize;
    unsigned long long numBlock = fs_stats.f_blocks;
    unsigned long long freeBlock = fs_stats.f_bavail;

    long long total = blockSize * numBlock;
    long long free = freeBlock * blockSize;
    long long used = total - free;
    long usagePer = (float) used / total * 100;
    long gb = pow(2, 30);

    disk.available = free / gb;
    disk.total = total / gb;
    disk.usage = usagePer;
    disk.used = used / gb;
    disk.unit = "GB";
    
    return disk;
}

memoryInfo getMemory() {
    ifstream file;
    file.open("/proc/meminfo");

    long mb = pow(2, 10);

    string line;
    memoryInfo memory;
    while (getline(file, line)){
        char check = ':';
        string key;
        long value;
        string right;        
        string unit;

        int index = line.find(check);
        key = line.substr(0,index);
        right = line.substr(index+1);
        stringstream ss(right);

        ss >> value;            
        ss >> unit;
        memory.unit = "MB";
        value = value / mb;

        if (key == "MemTotal") {
            memory.total = value;

        } else if (key == "MemAvailable") {
            memory.available = value;
        }
    }

    file.close();

    memory.used = memory.total - memory.available;
    memory.usagePer = (float)memory.used / memory.total * 100;

    return memory;
}

int main() {
    memoryInfo memory = getMemory();
    diskInfo disk = getDisk();


}
