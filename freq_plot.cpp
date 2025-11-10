#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "SignalFilterUtilsiir.h"  

int main() {
    using namespace Filter;

    // --- 1. 从 input.txt 读取原始信号 ---
    std::ifstream infile("input.txt");
    if (!infile.is_open()) {
        std::cerr << "无法打开 input.txt 文件" << std::endl;
        return -1;
    }

    std::vector<double> rawData;
    double value;
    while (infile >> value) {
        rawData.push_back(value);
    }
    infile.close();

    if (rawData.empty()) {
        std::cerr << "input.txt 中没有数据" << std::endl;
        return -1;
    }

    // --- 2. 选择滤波器类型 ---
    // 示例：200 Hz 采样率下 0.5–30 Hz 带通
    IIR_BANDWIDTH_RANGE filterType = IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_DOT_5_30;

    std::vector<double> filteredData;
    int windowSize = rawData.size();  // 滤波窗口长度

    // --- 3. 执行滤波 ---
    IIR::Filter(filterType, rawData, filteredData, windowSize);

    // --- 4. 保存结果到 output.txt ---
    std::ofstream outfile("output.txt");
    if (!outfile.is_open()) {
        std::cerr << "无法创建 output.txt 文件" << std::endl;
        return -1;
    }

    for (auto v : filteredData) {
        outfile << v << "\n";
    }
    outfile.close();

    std::cout << "滤波完成，结果已保存至 output.txt" << std::endl;
    return 0;
}
