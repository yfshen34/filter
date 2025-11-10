 /// @file SignalFilterUtilsiir.h
 /// @brief SignalFilterUtilsiir 
 /// @createtime 2025-05-19

#ifndef SIGNALFILTERUTILS_H
#define SIGNALFILTERUTILS_H
#include <unordered_map>
#include <cstring>
#include <vector>
#include <string>

namespace Filter {

class  Coefficient{
public:
    Coefficient(const std::vector<double> &a, const std::vector<double> &b)
    :a_(a),b_(b)
    {

    } 

    std::vector<double> GetA() const {
        return a_ ;
    } ;

    std::vector<double> GetB() const{
        return b_ ;
    } ;

    bool IsEmpty(){
        return a_.empty() & b_.empty() ;
    }
private:
    Coefficient & operator=(const Coefficient&) = delete ;
    const std::vector<double> a_ ;
    const std::vector<double> b_ ;
} ;

enum class IIR_BANDWIDTH_RANGE{
    HZ_200_BANDWIDTH_DOT_1_98,
    HZ_200_BANDWIDTH_47_53,
    HZ_200_BANDWIDTH_DOT_1_30,
    HZ_200_BANDWIDTH_1_98,
    HZ_200_BANDWIDTH_2_98,
    HZ_200_BANDWIDTH_50,
    HZ_200_BANDWIDTH_DOT_5_30,
    HZ_200_BANDWIDTH_DOT_5_98,
    UNKNOWN,
} ;

const std::unordered_map<IIR_BANDWIDTH_RANGE, Coefficient> COEFFICIENT = {
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_DOT_1_98,
        {
            {1,-0.0843604199895252,-1.90335938014339,0.0768377528372997,0.910919730092237},
            {0.954420583383375,0,-1.90884116676675,0,0.954420583383375}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_47_53,
        {
            {1, -9.71445146547012e-16, 3.50778620739079, -2.56739074444567e-15, 4.64090241268672, -2.28983498828939e-15, 2.74265282112038, -6.86950496486816e-16, 0.610534807561225},
            {0.781367265547443, -3.84465841297061e-16, 3.12546906218977, -1.15339752389118e-15, 4.68820359328466, -1.15339752389118e-15, 3.12546906218977, -3.84465841297061e-16, 0.781367265547443}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_DOT_1_30,
        {
            {1,-2.74724350242820,2.77009168108149,-1.29611778399003,0.273274785519147},
            {0.130407546378924,0,-0.260815092757848,0,0.130407546378924}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_1_98,
        {
            {1,-0.161079356400323,-7.50403132450138,1.04957890778971,24.6630421132166,-2.93369287079920,-46.3683341512220,4.55961805906101,54.5405904378722,-4.25565966642937,-41.0984203716556,2.38515901828230,19.3741105482729,-0.743265951066800,-5.22368327650893,0.0993418350804510,0.616726049200011},
            {0.785319074771529,0,-6.28255259817223,0,21.9889340936028,0,-43.9778681872056,0,54.9723352340070,0,-43.9778681872056,0,21.9889340936028,0,-6.28255259817223,0,0.785319074771529}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_2_98,
        {
            {1,8.881784197001252e-16,-1.822694925196310,-9.992007221626409e-16,0.837181651256024},
            {0.914969144113084,0,-1.829938288226167,0,0.914969144113084}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_50,
        {
            {1,-3.05311331771918e-16,2.62355180660524,-6.08122226439088e-16,2.31468258108911,-2.86629396097301e-16,0.685535977284663},
            {0.827971295622376,-3.04191719090949e-16,2.48391388686713,-6.08383438181898e-16,2.48391388686713,-3.04191719090949e-16,0.827971295622376}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_DOT_5_30,
        {
            {1,-2.74502469747044,2.77927520338500,-1.31169832394836,0.277577757683566},
            {0.127623558135965,0,-0.255247116271930,0,0.127623558135965}
        }
    },
    {IIR_BANDWIDTH_RANGE::HZ_200_BANDWIDTH_DOT_5_98,
        {
            {1,-0.0665911060260387,-1.88692953194065,0.0595804345645004,0.894874344616637},
            {0.945976856002791,0,-1.89195371200558,0,0.945976856002791}
        }
    },
} ;

inline const Coefficient GetCofficient(const IIR_BANDWIDTH_RANGE &IIRRange){
    auto it = COEFFICIENT.find(IIRRange);
    if (it != COEFFICIENT.end()) {
        return it->second;
    }
    // 返回一个空系数，避免未找到时崩溃
    static const Coefficient emptyCoeff({}, {});
    return emptyCoeff;
}

class IIR{
public:
    template<typename  T>   
    static void Filter(const IIR_BANDWIDTH_RANGE &IIRRange, const std::vector<T> &rawData, std::vector<T> &filterData, int windowSize){
        Coefficient coefficient = GetCofficient(IIRRange) ;
        Filter(coefficient, rawData, filterData, windowSize) ;
    }
    
    template<typename T>
    static void Filter(const Coefficient &coefficient, const std::vector<T> &rawData, std::vector<T> &filterData, int /*windowSize*/){
    const std::vector<double> &a = coefficient.GetA();
    const std::vector<double> &b = coefficient.GetB();

    int aSize = a.size();
    int bSize = b.size();
    int N = rawData.size();

    filterData.assign(N, 0.0);

    for (int n = 0; n < N; ++n) {
        double out = 0.0;

        // 输入部分: b * x
        for (int k = 0; k < bSize; ++k) {
            if (n - k >= 0)
                out += b[k] * rawData[n - k];
        }

        // 输出部分: -a * y
        for (int k = 1; k < aSize; ++k) {
            if (n - k >= 0)
                out -= a[k] * filterData[n - k];
        }

        filterData[n] = out;
    }
    }
} ;

}


#endif