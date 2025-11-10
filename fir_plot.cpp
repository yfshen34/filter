#include <iostream>
#include "SignalFilterUtilsFir.h"

namespace FF = Filter;

int main() {
    FF::FIRCoefficient coeff = FF::GetCoefficient(FF::FIR_FILTER_RANGE::LOWPASS_30HZ);

    if (coeff.IsEmpty()) {
        std::cerr << "FIR coefficient is empty!" << std::endl;
        return 1;
    }

    // 输出频率响应到 CSV
    FF::FIR::FrequencyResponseCSV(coeff, "fir_frequency_response.csv", 200.0, 1024);

    // 示例滤波
    std::vector<double> rawSignal = {1,2,3,4,5,6,7,8,9,10};
    std::vector<double> filteredSignal;
    FF::FIR::Filter(coeff, rawSignal, filteredSignal, 10);

    std::ofstream fout("fir_filtered.csv");
    for (auto v : filteredSignal) fout << v << "\n";
    fout.close();

    std::cout << "Filtered signal saved to fir_filtered.csv" << std::endl;
    return 0;
}
