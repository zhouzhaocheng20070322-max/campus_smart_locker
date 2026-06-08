/**
 * 校园智能共享快递取件柜 - 核心功能模拟程序 (C++版本)
 * 工程概论课程设计作品
 * 功能演示：扫码取件、柜格状态查看、空位监测、批量取件
 * 
 * 编译命令 (g++): g++ -std=c++11 campus_locker_simulator.cpp -o locker
 * 运行命令: ./locker (Linux/Mac) 或 locker.exe (Windows)
 */

#include <iostream>
#include <iomanip>
#include <map>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

// 柜格信息结构体
struct LockerInfo {
    int status;     // 0=空, 1=有包裹
    string type;    // "小", "中", "大"
    string code;    // 取件码
};

// 智能快递柜类
class SmartLocker {
private:
    map<string, LockerInfo> lockers;      // 柜格编号 -> 柜格信息
    map<string, string> pickupCodes;      // 取件码 -> 柜格编号
    
public:
    // 构造函数：初始化柜格
    SmartLocker() {
        // 初始化小件柜 (A01-A05)
        for (int i = 1; i <= 5; i++) {
            string id = "A" + (i < 10 ? "0" + to_string(i) : to_string(i));
            lockers[id] = {0, "小", ""};
        }
        // 初始化中件柜 (B01-B04)
        for (int i = 1; i <= 4; i++) {
            string id = "B" + (i < 10 ? "0" + to_string(i) : to_string(i));
            lockers[id] = {0, "中", ""};
        }
        // 初始化大件柜 (C01-C03)
        for (int i = 1; i <= 3; i++) {
            string id = "C" + (i < 10 ? "0" + to_string(i) : to_string(i));
            lockers[id] = {0, "大", ""};
        }
    }
    
    // 投递包裹（快递员使用）
    bool addPackage(const string& size, const string& pickupCode, string& outLockerId) {
        for (auto& item : lockers) {
            if (item.second.status == 0 && item.second.type == size) {
                item.second.status = 1;
                item.second.code = pickupCode;
                pickupCodes[pickupCode] = item.first;
                outLockerId = item.first;
                return true;
            }
        }
        return false;
    }
    
    // 取件码取件
    bool pickupByCode(const string& pickupCode, string& outLockerId) {
        if (pickupCodes.find(pickupCode) != pickupCodes.end()) {
            outLockerId = pickupCodes[pickupCode];
            if (lockers[outLockerId].status == 1) {
                lockers[outLockerId].status = 0;      // 清空柜格
                lockers[outLockerId].code = "";       // 清空取件码
                pickupCodes.erase(pickupCode);        // 删除映射
                return true;
            }
        }
        return false;
    }
    
    // 获取各类型空柜格数量
    void getEmptyCount(int& smallEmpty, int& mediumEmpty, int& largeEmpty) {
        smallEmpty = mediumEmpty = largeEmpty = 0;
        for (const auto& item : lockers) {
            if (item.second.status == 0) {
                if (item.second.type == "小") smallEmpty++;
                else if (item.second.type == "中") mediumEmpty++;
                else if (item.second.type == "大") largeEmpty++;
            }
        }
    }
    
    // 获取各类型占用柜格数量
    void getOccupiedCount(int& smallOcc, int& mediumOcc, int& largeOcc) {
        smallOcc = mediumOcc = largeOcc = 0;
        for (const auto& item : lockers) {
            if (item.second.status == 1) {
                if (item.second.type == "小") smallOcc++;
                else if (item.second.type == "中") mediumOcc++;
                else if (item.second.type == "大") largeOcc++;
            }
        }
    }
    
    // 显示所有柜格状态（调试用）
    void showAllLockers() {
        cout << "\n" << string(55, '=') << endl;
        
        // 获取当前时间
        time_t now = time(nullptr);
        tm* localTime = localtime(&now);
        cout << "柜格状态总览 - 更新时间: " 
             << setfill('0') << setw(2) << localTime->tm_hour << ":"
             << setw(2) << localTime->tm_min << ":"
             << setw(2) << localTime->tm_sec << endl;
        
        cout << string(55, '=') << endl;
        cout << left << setw(8) << "编号" 
             << setw(8) << "类型" 
             << setw(12) << "状态" 
             << setw(10) << "取件码" << endl;
        cout << string(55, '-') << endl;
        
        for (const auto& item : lockers) {
            string status = (item.second.status == 1) ? "有包裹" : "空";
            string code = (item.second.status == 1) ? item.second.code : "-";
            cout << left << setw(8) << item.first
                 << setw(8) << item.second.type
                 << setw(12) << status
                 << setw(10) << code << endl;
        }
        cout << string(55, '=') << endl;
    }
    
    // 批量取件
    int batchPickup(const vector<string>& codes, vector<string>& results) {
        int successCount = 0;
        results.clear();
        
        for (const string& code : codes) {
            string lockerId;
            if (pickupByCode(code, lockerId)) {
                successCount++;
                results.push_back("✓ " + lockerId + " 取件成功");
            } else {
                results.push_back("✗ " + code + " 无效或已被取走");
            }
        }
        return successCount;
    }
};

// 显示快递柜LED屏幕信息
void displayScreen(SmartLocker& locker) {
    int smallEmpty, mediumEmpty, largeEmpty;
    int smallOcc, mediumOcc, largeOcc;
    
    locker.getEmptyCount(smallEmpty, mediumEmpty, largeEmpty);
    locker.getOccupiedCount(smallOcc, mediumOcc, largeOcc);
    
    cout << "\n" << string(44, '█') << endl;
    cout << "      校园智能快递柜 - 欢迎使用" << endl;
    cout << string(44,'█')<< endl;
    cout << "  小件柜: 空" << smallEmpty << "个 | 占用" << smallOcc << "个" << endl;
    cout << "  中件柜: 空" << mediumEmpty << "个 | 占用" << mediumOcc << "个" << endl;
    cout << "  大件柜: 空" << largeEmpty << "个 | 占用" << largeOcc << "个" << endl;
    cout << string(44, '█') << endl;
}

// 分割字符串（用于批量取件输入）
vector<string> splitString(const string& str, char delimiter) {
    vector<string> result;
    string current;
    for (char c : str) {
        if (c == delimiter) {
            if (!current.empty()) {
                result.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) {
        result.push_back(current);
    }
    return result;
}

// 主函数
int main() {
    cout << "\n" << string(50, '=') << endl;
    cout << "  校园智能共享快递取件柜 V1.0 (C++)" << endl;
    cout << "  工程概论课程设计 - 核心功能模拟" << endl;
    cout << string(50, '=') << endl;
    
    SmartLocker locker;
    
    // 预置测试数据
    struct TestPackage { string size; string code; };
    vector<TestPackage> testPackages = {
        {"小", "123456"}, {"小", "234567"}, {"中", "345678"}, {"大", "456789"}
    };
    
    for (const auto& pkg : testPackages) {
        string lockerId;
        if (locker.addPackage(pkg.size, pkg.code, lockerId)) {
            cout << "[初始] 包裹已投递 - 柜格:" << lockerId 
                 << " 类型:" << pkg.size << " 取件码:" << pkg.code << endl;
        }
    }
    
    cout << "\n💡 提示: 你可以输入以上测试取件码来体验取件功能" << endl;
    
    int choice;
    while (true) {
        displayScreen(locker);
        
        cout << "\n请选择操作:" << endl;
        cout << "  1. 输入取件码取件" << endl;
        cout << "  2. 批量取件（输入多个取件码，用逗号分隔）" << endl;
        cout << "  3. 查看所有柜格详细状态" << endl;
        cout << "  4. 查看各类型空柜格数量" << endl;
        cout << "  0. 退出程序" << endl;
        
        cout << "\n请输入选项: ";
        cin >> choice;
        cin.ignore();  // 清除换行符
        
        if (choice == 0) {
            cout << "感谢使用，再见！" << endl;
            break;
        }
        else if (choice == 1) {
            string code;
            cout << "请输入取件码: ";
            getline(cin, code);
            
            string lockerId;
            if (locker.pickupByCode(code, lockerId)) {
                cout << "\n✅ 取件成功！" << lockerId << " 柜门已打开，请取走包裹" << endl;
                cout << "⚠️  请记得关闭柜门" << endl;
            } else {
                cout << "\n❌ 取件失败！取件码 " << code << " 无效或包裹已被取走" << endl;
            }
        }
        else if (choice == 2) {
            string input;
            cout << "请输入取件码（多个用逗号分隔，如: 123456,234567）: ";
            getline(cin, input);
            
            vector<string> codes = splitString(input, ',');
            vector<string> results;
            int count = locker.batchPickup(codes, results);
            
            cout << "\n批量取件结果: 成功 " << count << "/" << codes.size() << " 个" << endl;
            for (const string& r : results) {
                cout << "  " << r << endl;
            }
        }
        else if (choice == 3) {
            locker.showAllLockers();
        }
        else if (choice == 4) {
            int smallEmpty, mediumEmpty, largeEmpty;
            locker.getEmptyCount(smallEmpty, mediumEmpty, largeEmpty);
            cout << "\n📦 各类型空柜格数量:" << endl;
            cout << "  小件柜: " << smallEmpty << " 个" << endl;
            cout << "  中件柜: " << mediumEmpty << " 个" << endl;
            cout << "  大件柜: " << largeEmpty << " 个" << endl;
        }
        else {
            cout << "❌ 无效选项，请重新输入" << endl;
        }
        
        cout << "\n按回车键继续...";
        cin.ignore();
        cout << "\n\n";
    }
    
    return 0;
}