#include <iostream>
#include <string>
#include <fstream>
#include <thread>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <unistd.h>
using namespace std;
struct SdcardValue {
	string CIP;
	short int LogCreate;
	int Take;
	int Rate;
	int Wait;
	string Algorithm;
	short int IdlePlan;
	short int I_P_cpu[9];
	short int Occupancy;
	float O_cpu[9];
};
struct CoreValue {
	float Usage[9];
};
struct Usage {
	string CIPV;
	// 0为总cpu 1为cpu 2为cpu1 以此类推
	long long total_time[9];
	long long idle_time[9];
};
struct BanCore {
	short int cpu_[8];
};
CoreValue Algorithm(string algorithm, int take, int rate); // 算法选择器
CoreValue NeighborhoodMean(int take, int rate); // 邻域均值
CoreValue OverallAverage(int take, int rate); // 整体均值
int BanPick(float Usage[9], short int IdlePlan, short int I_P_cpu[9], short int Occupancy, float O_cpu[9]);
bool BP(short int cpu_num, bool bp);
Usage FormatProc(); // 读取proc/stat
int CipLogOutput(short int level, string detail); // 调试日志
SdcardValue ExternalPparameter(string EP[30]); // 处理传入参数
string ReadSys(const char *file_name);
bool WriteSysCpuOnline(const char *file_name, bool ws);
static short int LC = 0;
const double P_EPS = 1e-6;
const double N_EPS = -1e-6;

int main(int argc, char **argv) {
	// 接受外部参数
	char **temp = argv;
	short int i = 0;
	string EP[30];
	while( *temp != NULL ) {
		istringstream str(*temp);
		str >> EP[i];
		i++;
		++temp;
	}
	SdcardValue cip;
	// 处理外部参数
	cip = ExternalPparameter(EP);
	// 根据 ExternalPparameter 返回值判断是否运行cip主程序
	if ((cip.CIP.compare("CoreIdleProgram")) == 0) {
		CoreValue cv;
		// 算法选择并调用
		cv = Algorithm(cip.Algorithm, cip.Take, cip.Rate);
		// B/P Core
		short int ban_stat = BanPick(cv.Usage, cip.IdlePlan, cip.I_P_cpu, cip.Occupancy, cip.O_cpu);
		// 根据 BanPick 返回值记录日志
		if (ban_stat == 1) {
			CipLogOutput(2, "Ban success");
		} else if (ban_stat == 2) {
			CipLogOutput(2, "Pick success");
		} else {
			CipLogOutput(0, "B/P Error");
		}
		CipLogOutput(2, "SUCCESS");
		// 根据设定值休眠
		usleep(cip.Wait * 1000);
		return 0;
	} else if ((cip.CIP.compare("cipShell")) == 0) {
		// 如果运行了cipShell 类参数则直接结束
		return 0;
	} else {
		return 0;
	}
	return 0;
}
CoreValue Algorithm(string algorithm, int take, int rate) {
	CoreValue cv;
	// 算法选择并错误处理
	if ((algorithm.compare("NeighborhoodMean")) == 0) {
		CipLogOutput(1, "algorithm select NeighborhoodMean");
		// 执行算法
		cv = NeighborhoodMean(take, rate);
	} else if ((algorithm.compare("OverallAverage")) == 0) {
		CipLogOutput(1, "algorithm select OverallAverage");
		// 执行算法
		cv = OverallAverage(take, rate);
	} else {
		CipLogOutput(0, "algorithm select error");
		exit (0);
	}
	return cv;
}
CoreValue NeighborhoodMean(int take, int rate) {
	CoreValue cv;
	Usage t;
	int rate_add = rate;
	long long total_cpu_0, total_cpu0_0, total_cpu1_0, total_cpu2_0, total_cpu3_0, total_cpu4_0, total_cpu5_0, total_cpu6_0, total_cpu7_0;
	long long total_cpu_1, total_cpu0_1, total_cpu1_1, total_cpu2_1, total_cpu3_1, total_cpu4_1, total_cpu5_1, total_cpu6_1, total_cpu7_1;
	long long total_cpu_2, total_cpu0_2, total_cpu1_2, total_cpu2_2, total_cpu3_2, total_cpu4_2, total_cpu5_2, total_cpu6_2, total_cpu7_2;
	int idle_cpu_0, idle_cpu0_0, idle_cpu1_0, idle_cpu2_0, idle_cpu3_0, idle_cpu4_0, idle_cpu5_0, idle_cpu6_0, idle_cpu7_0;
	int idle_cpu_1, idle_cpu0_1, idle_cpu1_1, idle_cpu2_1, idle_cpu3_1, idle_cpu4_1, idle_cpu5_1, idle_cpu6_1, idle_cpu7_1;
	int idle_cpu_2, idle_cpu0_2, idle_cpu1_2, idle_cpu2_2, idle_cpu3_2, idle_cpu4_2, idle_cpu5_2, idle_cpu6_2, idle_cpu7_2;
	float usage_cpu_0, usage_cpu0_0, usage_cpu1_0, usage_cpu2_0, usage_cpu3_0, usage_cpu4_0, usage_cpu5_0, usage_cpu6_0, usage_cpu7_0;
	float usage_cpu_1, usage_cpu0_1, usage_cpu1_1, usage_cpu2_1, usage_cpu3_1, usage_cpu4_1, usage_cpu5_1, usage_cpu6_1, usage_cpu7_1;
	float usage_cpu_2 = 0, usage_cpu0_2 = 0, usage_cpu1_2 = 0, usage_cpu2_2 = 0, usage_cpu3_2 = 0, usage_cpu4_2 = 0, usage_cpu5_2 = 0, usage_cpu6_2 = 0, usage_cpu7_2 = 0;

	while (rate_add <= take) {
		t = FormatProc();
		total_cpu_0 = t.total_time[0];
		idle_cpu_0 = t.idle_time[0];
		total_cpu0_0 = t.total_time[1];
		idle_cpu0_0 = t.idle_time[1];
		total_cpu1_0 = t.total_time[2];
		idle_cpu1_0 = t.idle_time[2];
		total_cpu2_0 = t.total_time[3];
		idle_cpu2_0 = t.idle_time[3];
		total_cpu3_0 = t.total_time[4];
		idle_cpu3_0 = t.idle_time[4];
		total_cpu4_0 = t.total_time[5];
		idle_cpu4_0 = t.idle_time[5];
		total_cpu5_0 = t.total_time[6];
		idle_cpu5_0 = t.idle_time[6];
		total_cpu6_0 = t.total_time[7];
		idle_cpu6_0 = t.idle_time[7];
		total_cpu7_0 = t.total_time[8];
		idle_cpu7_0 = t.idle_time[8];
		usleep(rate * 1000);
		t = FormatProc();
		total_cpu_1 = t.total_time[0];
		idle_cpu_1 = t.idle_time[0];
		total_cpu0_1 = t.total_time[1];
		idle_cpu0_1 = t.idle_time[1];
		total_cpu1_1 = t.total_time[2];
		idle_cpu1_1 = t.idle_time[2];
		total_cpu2_1 = t.total_time[3];
		idle_cpu2_1 = t.idle_time[3];
		total_cpu3_1 = t.total_time[4];
		idle_cpu3_1 = t.idle_time[4];
		total_cpu4_1 = t.total_time[5];
		idle_cpu4_1 = t.idle_time[5];
		total_cpu5_1 = t.total_time[6];
		idle_cpu5_1 = t.idle_time[6];
		total_cpu6_1 = t.total_time[7];
		idle_cpu6_1 = t.idle_time[7];
		total_cpu7_1 = t.total_time[8];
		idle_cpu7_1 = t.idle_time[8];
		usleep(rate * 1000);
		t = FormatProc();
		total_cpu_2 = t.total_time[0];
		idle_cpu_2 = t.idle_time[0];
		total_cpu0_2 = t.total_time[1];
		idle_cpu0_2 = t.idle_time[1];
		total_cpu1_2 = t.total_time[2];
		idle_cpu1_2 = t.idle_time[2];
		total_cpu2_2 = t.total_time[3];
		idle_cpu2_2 = t.idle_time[3];
		total_cpu3_2 = t.total_time[4];
		idle_cpu3_2 = t.idle_time[4];
		total_cpu4_2 = t.total_time[5];
		idle_cpu4_2 = t.idle_time[5];
		total_cpu5_2 = t.total_time[6];
		idle_cpu5_2 = t.idle_time[6];
		total_cpu6_2 = t.total_time[7];
		idle_cpu6_2 = t.idle_time[7];
		total_cpu7_2 = t.total_time[8];
		idle_cpu7_2 = t.idle_time[8];

		usage_cpu_0 = (idle_cpu_1 - idle_cpu_0) * (1.00 / (total_cpu_1 - total_cpu_0));
		usage_cpu_1 = (idle_cpu_2 - idle_cpu_1) * (1.00 / (total_cpu_2 - total_cpu_1));
		usage_cpu0_0 = (idle_cpu0_1 - idle_cpu0_0) * (1.00 / (total_cpu0_1 - total_cpu0_0));
		usage_cpu0_1 = (idle_cpu0_2 - idle_cpu0_1) * (1.00 / (total_cpu0_2 - total_cpu0_1));
		usage_cpu1_0 = (idle_cpu1_1 - idle_cpu1_0) * (1.00 / (total_cpu1_1 - total_cpu1_0));
		usage_cpu1_1 = (idle_cpu1_2 - idle_cpu1_1) * (1.00 / (total_cpu1_2 - total_cpu1_1));
		usage_cpu2_0 = (idle_cpu2_1 - idle_cpu2_0) * (1.00 / (total_cpu2_1 - total_cpu2_0));
		usage_cpu2_1 = (idle_cpu2_2 - idle_cpu2_1) * (1.00 / (total_cpu2_2 - total_cpu2_1));
		usage_cpu3_0 = (idle_cpu3_1 - idle_cpu3_0) * (1.00 / (total_cpu3_1 - total_cpu3_0));
		usage_cpu3_1 = (idle_cpu3_2 - idle_cpu3_1) * (1.00 / (total_cpu3_2 - total_cpu3_1));
		usage_cpu4_0 = (idle_cpu4_1 - idle_cpu4_0) * (1.00 / (total_cpu4_1 - total_cpu4_0));
		usage_cpu4_1 = (idle_cpu4_2 - idle_cpu4_1) * (1.00 / (total_cpu4_2 - total_cpu4_1));
		usage_cpu5_0 = (idle_cpu5_1 - idle_cpu5_0) * (1.00 / (total_cpu5_1 - total_cpu5_0));
		usage_cpu5_1 = (idle_cpu5_2 - idle_cpu5_1) * (1.00 / (total_cpu5_2 - total_cpu5_1));
		usage_cpu6_0 = (idle_cpu6_1 - idle_cpu6_0) * (1.00 / (total_cpu6_1 - total_cpu6_0));
		usage_cpu6_1 = (idle_cpu6_2 - idle_cpu6_1) * (1.00 / (total_cpu6_2 - total_cpu6_1));
		usage_cpu7_0 = (idle_cpu7_1 - idle_cpu7_0) * (1.00 / (total_cpu7_1 - total_cpu7_0));
		usage_cpu7_1 = (idle_cpu7_2 - idle_cpu7_1) * (1.00 / (total_cpu7_2 - total_cpu7_1));

		if (usage_cpu_2 > N_EPS && usage_cpu_2 < P_EPS ) {
			usage_cpu_2 = (usage_cpu_0 + usage_cpu_1) * 0.5;
			usage_cpu0_2 = (usage_cpu0_0 + usage_cpu0_1) * 0.5;
			usage_cpu1_2 = (usage_cpu1_0 + usage_cpu1_1) * 0.5;
			usage_cpu2_2 = (usage_cpu2_0 + usage_cpu2_1) * 0.5;
			usage_cpu3_2 = (usage_cpu3_0 + usage_cpu3_1) * 0.5;
			usage_cpu4_2 = (usage_cpu4_0 + usage_cpu4_1) * 0.5;
			usage_cpu5_2 = (usage_cpu5_0 + usage_cpu5_1) * 0.5;
			usage_cpu6_2 = (usage_cpu6_0 + usage_cpu6_1) * 0.5;
			usage_cpu7_2 = (usage_cpu7_0 + usage_cpu7_1) * 0.5;
		} else {
			usage_cpu_2 = (usage_cpu_2 + ((usage_cpu_0 + usage_cpu_1) * 0.5)) * 0.5;
			usage_cpu0_2 = (usage_cpu0_2 + ((usage_cpu0_0 + usage_cpu0_1) * 0.5)) * 0.5;
			usage_cpu1_2 = (usage_cpu1_2 + ((usage_cpu1_0 + usage_cpu1_1) * 0.5)) * 0.5;
			usage_cpu2_2 = (usage_cpu2_2 + ((usage_cpu2_0 + usage_cpu2_1) * 0.5)) * 0.5;
			usage_cpu3_2 = (usage_cpu3_2 + ((usage_cpu3_0 + usage_cpu3_1) * 0.5)) * 0.5;
			usage_cpu4_2 = (usage_cpu4_2 + ((usage_cpu4_0 + usage_cpu4_1) * 0.5)) * 0.5;
			usage_cpu5_2 = (usage_cpu5_2 + ((usage_cpu5_0 + usage_cpu5_1) * 0.5)) * 0.5;
			usage_cpu6_2 = (usage_cpu6_2 + ((usage_cpu6_0 + usage_cpu6_1) * 0.5)) * 0.5;
			usage_cpu7_2 = (usage_cpu7_2 + ((usage_cpu7_0 + usage_cpu7_1) * 0.5)) * 0.5;
		}
		usleep(rate * 1000);
		rate_add += rate;
	}
	cv.Usage[0] = (1 - usage_cpu_2);
	cv.Usage[1] = (1 - usage_cpu0_2);
	cv.Usage[2] = (1 - usage_cpu1_2);
	cv.Usage[3] = (1 - usage_cpu2_2);
	cv.Usage[4] = (1 - usage_cpu3_2);
	cv.Usage[5] = (1 - usage_cpu4_2);
	cv.Usage[6] = (1 - usage_cpu5_2);
	cv.Usage[7] = (1 - usage_cpu6_2);
	cv.Usage[8] = (1 - usage_cpu7_2);
	return cv;
}
CoreValue OverallAverage(int take, int rate) {
	CoreValue cv;
	Usage t;
	int rate_add = rate;
	short int divide = 0;
	long long total_cpu_0, total_cpu0_0, total_cpu1_0, total_cpu2_0, total_cpu3_0, total_cpu4_0, total_cpu5_0, total_cpu6_0, total_cpu7_0;
	long long total_cpu_1, total_cpu0_1, total_cpu1_1, total_cpu2_1, total_cpu3_1, total_cpu4_1, total_cpu5_1, total_cpu6_1, total_cpu7_1;
	long long total_cpu_2, total_cpu0_2, total_cpu1_2, total_cpu2_2, total_cpu3_2, total_cpu4_2, total_cpu5_2, total_cpu6_2, total_cpu7_2;
	int idle_cpu_0, idle_cpu0_0, idle_cpu1_0, idle_cpu2_0, idle_cpu3_0, idle_cpu4_0, idle_cpu5_0, idle_cpu6_0, idle_cpu7_0;
	int idle_cpu_1, idle_cpu0_1, idle_cpu1_1, idle_cpu2_1, idle_cpu3_1, idle_cpu4_1, idle_cpu5_1, idle_cpu6_1, idle_cpu7_1;
	int idle_cpu_2, idle_cpu0_2, idle_cpu1_2, idle_cpu2_2, idle_cpu3_2, idle_cpu4_2, idle_cpu5_2, idle_cpu6_2, idle_cpu7_2;
	float usage_cpu_0, usage_cpu0_0, usage_cpu1_0, usage_cpu2_0, usage_cpu3_0, usage_cpu4_0, usage_cpu5_0, usage_cpu6_0, usage_cpu7_0;
	float usage_cpu_1, usage_cpu0_1, usage_cpu1_1, usage_cpu2_1, usage_cpu3_1, usage_cpu4_1, usage_cpu5_1, usage_cpu6_1, usage_cpu7_1;
	float usage_cpu_2 = 0, usage_cpu0_2 = 0, usage_cpu1_2 = 0, usage_cpu2_2 = 0, usage_cpu3_2 = 0, usage_cpu4_2 = 0, usage_cpu5_2 = 0, usage_cpu6_2 = 0, usage_cpu7_2 = 0;

	while (rate_add <= take) {
		t = FormatProc();
		total_cpu_0 = t.total_time[0];
		idle_cpu_0 = t.idle_time[0];
		total_cpu0_0 = t.total_time[1];
		idle_cpu0_0 = t.idle_time[1];
		total_cpu1_0 = t.total_time[2];
		idle_cpu1_0 = t.idle_time[2];
		total_cpu2_0 = t.total_time[3];
		idle_cpu2_0 = t.idle_time[3];
		total_cpu3_0 = t.total_time[4];
		idle_cpu3_0 = t.idle_time[4];
		total_cpu4_0 = t.total_time[5];
		idle_cpu4_0 = t.idle_time[5];
		total_cpu5_0 = t.total_time[6];
		idle_cpu5_0 = t.idle_time[6];
		total_cpu6_0 = t.total_time[7];
		idle_cpu6_0 = t.idle_time[7];
		total_cpu7_0 = t.total_time[8];
		idle_cpu7_0 = t.idle_time[8];
		usleep(rate * 1000);
		t = FormatProc();
		total_cpu_1 = t.total_time[0];
		idle_cpu_1 = t.idle_time[0];
		total_cpu0_1 = t.total_time[1];
		idle_cpu0_1 = t.idle_time[1];
		total_cpu1_1 = t.total_time[2];
		idle_cpu1_1 = t.idle_time[2];
		total_cpu2_1 = t.total_time[3];
		idle_cpu2_1 = t.idle_time[3];
		total_cpu3_1 = t.total_time[4];
		idle_cpu3_1 = t.idle_time[4];
		total_cpu4_1 = t.total_time[5];
		idle_cpu4_1 = t.idle_time[5];
		total_cpu5_1 = t.total_time[6];
		idle_cpu5_1 = t.idle_time[6];
		total_cpu6_1 = t.total_time[7];
		idle_cpu6_1 = t.idle_time[7];
		total_cpu7_1 = t.total_time[8];
		idle_cpu7_1 = t.idle_time[8];
		usleep(rate * 1000);
		t = FormatProc();
		total_cpu_2 = t.total_time[0];
		idle_cpu_2 = t.idle_time[0];
		total_cpu0_2 = t.total_time[1];
		idle_cpu0_2 = t.idle_time[1];
		total_cpu1_2 = t.total_time[2];
		idle_cpu1_2 = t.idle_time[2];
		total_cpu2_2 = t.total_time[3];
		idle_cpu2_2 = t.idle_time[3];
		total_cpu3_2 = t.total_time[4];
		idle_cpu3_2 = t.idle_time[4];
		total_cpu4_2 = t.total_time[5];
		idle_cpu4_2 = t.idle_time[5];
		total_cpu5_2 = t.total_time[6];
		idle_cpu5_2 = t.idle_time[6];
		total_cpu6_2 = t.total_time[7];
		idle_cpu6_2 = t.idle_time[7];
		total_cpu7_2 = t.total_time[8];
		idle_cpu7_2 = t.idle_time[8];

		usage_cpu_0 = (idle_cpu_1 - idle_cpu_0) * (1.00 / (total_cpu_1 - total_cpu_0));
		usage_cpu_1 = (idle_cpu_2 - idle_cpu_1) * (1.00 / (total_cpu_2 - total_cpu_1));
		usage_cpu0_0 = (idle_cpu0_1 - idle_cpu0_0) * (1.00 / (total_cpu0_1 - total_cpu0_0));
		usage_cpu0_1 = (idle_cpu0_2 - idle_cpu0_1) * (1.00 / (total_cpu0_2 - total_cpu0_1));
		usage_cpu1_0 = (idle_cpu1_1 - idle_cpu1_0) * (1.00 / (total_cpu1_1 - total_cpu1_0));
		usage_cpu1_1 = (idle_cpu1_2 - idle_cpu1_1) * (1.00 / (total_cpu1_2 - total_cpu1_1));
		usage_cpu2_0 = (idle_cpu2_1 - idle_cpu2_0) * (1.00 / (total_cpu2_1 - total_cpu2_0));
		usage_cpu2_1 = (idle_cpu2_2 - idle_cpu2_1) * (1.00 / (total_cpu2_2 - total_cpu2_1));
		usage_cpu3_0 = (idle_cpu3_1 - idle_cpu3_0) * (1.00 / (total_cpu3_1 - total_cpu3_0));
		usage_cpu3_1 = (idle_cpu3_2 - idle_cpu3_1) * (1.00 / (total_cpu3_2 - total_cpu3_1));
		usage_cpu4_0 = (idle_cpu4_1 - idle_cpu4_0) * (1.00 / (total_cpu4_1 - total_cpu4_0));
		usage_cpu4_1 = (idle_cpu4_2 - idle_cpu4_1) * (1.00 / (total_cpu4_2 - total_cpu4_1));
		usage_cpu5_0 = (idle_cpu5_1 - idle_cpu5_0) * (1.00 / (total_cpu5_1 - total_cpu5_0));
		usage_cpu5_1 = (idle_cpu5_2 - idle_cpu5_1) * (1.00 / (total_cpu5_2 - total_cpu5_1));
		usage_cpu6_0 = (idle_cpu6_1 - idle_cpu6_0) * (1.00 / (total_cpu6_1 - total_cpu6_0));
		usage_cpu6_1 = (idle_cpu6_2 - idle_cpu6_1) * (1.00 / (total_cpu6_2 - total_cpu6_1));
		usage_cpu7_0 = (idle_cpu7_1 - idle_cpu7_0) * (1.00 / (total_cpu7_1 - total_cpu7_0));
		usage_cpu7_1 = (idle_cpu7_2 - idle_cpu7_1) * (1.00 / (total_cpu7_2 - total_cpu7_1));

		if (usage_cpu_2 > N_EPS && usage_cpu_2 < P_EPS ) {
			usage_cpu_2 = (usage_cpu_0 + usage_cpu_1);
			usage_cpu0_2 = (usage_cpu0_0 + usage_cpu0_1);
			usage_cpu1_2 = (usage_cpu1_0 + usage_cpu1_1);
			usage_cpu2_2 = (usage_cpu2_0 + usage_cpu2_1);
			usage_cpu3_2 = (usage_cpu3_0 + usage_cpu3_1);
			usage_cpu4_2 = (usage_cpu4_0 + usage_cpu4_1);
			usage_cpu5_2 = (usage_cpu5_0 + usage_cpu5_1);
			usage_cpu6_2 = (usage_cpu6_0 + usage_cpu6_1);
			usage_cpu7_2 = (usage_cpu7_0 + usage_cpu7_1);
		} else {
			usage_cpu_2 = (usage_cpu_2 + usage_cpu_0 + usage_cpu_1);
			usage_cpu0_2 = (usage_cpu0_2 + usage_cpu0_0 + usage_cpu0_1);
			usage_cpu1_2 = (usage_cpu1_2 + usage_cpu1_0 + usage_cpu1_1);
			usage_cpu2_2 = (usage_cpu2_2 + usage_cpu2_0 + usage_cpu2_1);
			usage_cpu3_2 = (usage_cpu3_2 + usage_cpu3_0 + usage_cpu3_1);
			usage_cpu4_2 = (usage_cpu4_2 + usage_cpu4_0 + usage_cpu4_1);
			usage_cpu5_2 = (usage_cpu5_2 + usage_cpu5_0 + usage_cpu5_1);
			usage_cpu6_2 = (usage_cpu6_2 + usage_cpu6_0 + usage_cpu6_1);
			usage_cpu7_2 = (usage_cpu7_2 + usage_cpu7_0 + usage_cpu7_1);
		}
		usleep(rate * 1000);
		divide++;
		rate_add += rate;
	}

	cv.Usage[0] = (1 - (usage_cpu_2 * (1.00 / (divide + divide))));
	cv.Usage[1] = (1 - (usage_cpu0_2 * (1.00 / (divide + divide))));
	cv.Usage[2] = (1 - (usage_cpu1_2 * (1.00 / (divide + divide))));
	cv.Usage[3] = (1 - (usage_cpu2_2 * (1.00 / (divide + divide))));
	cv.Usage[4] = (1 - (usage_cpu3_2 * (1.00 / (divide + divide))));
	cv.Usage[5] = (1 - (usage_cpu4_2 * (1.00 / (divide + divide))));
	cv.Usage[6] = (1 - (usage_cpu5_2 * (1.00 / (divide + divide))));
	cv.Usage[7] = (1 - (usage_cpu6_2 * (1.00 / (divide + divide))));
	cv.Usage[8] = (1 - (usage_cpu7_2 * (1.00 / (divide + divide))));
	return cv;
}
int BanPick(float Usage[9], short int IdlePlan, short int I_P_cpu[9], short int Occupancy, float O_cpu[9]) {
	// 是否允许B/P
	bool bp[8];
	short int cpu_num[8] = {9, 9, 9, 9, 9, 9, 9, 9};
	// Ban/Pick 判断代码(由于第一次写的时候烧脑肝完了整段嵌套判断和循环,所以没有其他情况根本不想动)
	if (IdlePlan == 1) {
		if (Occupancy == 1) {
			short int num = 1;
			if (I_P_cpu[0] == 1) {
				if (Usage[0] < (O_cpu[0] * 0.01)) {
					bp[0] = true;
				} else {
					bp[0] = false;
				}
			} else {
				bp[0] = true;
			}
			// 各个核心
			while (num < 9) {
				if (I_P_cpu[num] == 1) {
					if (Usage[num] < (O_cpu[num] * 0.01)) {
						bp[num] = true;
					} else {
						bp[num] = false;
					}
				} else if (I_P_cpu[num] == 2) {
					if (Usage[num] < (O_cpu[num] * 0.01)) {
						bp[num] = true;
						cpu_num[num - 1] = num - 1;
					} else {
						cpu_num[num - 1] = num - 1;
						bp[num] = false;
					}
				} else {
					bp[num] = true;
				}
				num++;
			}
		} else {
			short int num = 1;
			if (Usage[0] < 0.08) {
				bp[0] = true;
			} else {
				bp[0] = false;
			}
			// 各个核心
			while (num < 9) {
				if (num == 8) {
					if (Usage[num] < 0.08) {
						bp[num] = true;
						cpu_num[num - 1] = num - 1;
					} else {
						cpu_num[num - 1] = num - 1;
						bp[num] = false;
					}
				} else {
					if (Usage[num] < 0.08) {
						bp[num] = true;
					} else {
						bp[num] = false;
					}
				}
				num++;
			}
		}
	} else {
		if (Occupancy == 1) {
			short int num = 1;
			if (Usage[0] < (O_cpu[0] * 0.01)) {
				bp[0] = true;
			} else {
				bp[0] = false;
			}
			// 各个核心
			while (num < 9) {
				if (num == 8) {
					if (Usage[num] < (O_cpu[num] * 0.01)) {
						bp[num] = true;
						cpu_num[num - 1] = num - 1;
					} else {
						cpu_num[num - 1] = num - 1;
						bp[num] = false;
					}
				} else {
					if (Usage[num] < (O_cpu[num] * 0.01)) {
						bp[num] = true;
					} else {
						bp[num] = false;
					}
				}
				num++;
			}
		} else {
			short int num = 1;
			if (Usage[0] < 0.08) {
				bp[0] = true;
			} else {
				bp[0] = false;
			}
			// 各个核心
			while (num < 9) {
				if (num == 8) {
					if (Usage[num] < 0.08) {
						bp[num] = true;
						cpu_num[num - 1] = num - 1;
					} else {
						cpu_num[num - 1] = num - 1;
						bp[num] = false;
					}
				} else {
					if (Usage[num] < 0.08) {
						bp[num] = true;
					} else {
						bp[num] = false;
					}
				}
				num++;
			}
		}
	}
	if (bp[0] && bp[1] && bp[2] && bp[3] && bp[4] && bp[5] && bp[6] && bp[7]) { // 当01234567全部为true时Ban核心
		short int i = 7;
		while (i >= 0) {
			BP(cpu_num[i], false);
			usleep(200);
			i--;
		}
		return 1;
	} else { // if ((!bp[0]) || (!bp[1]) || (!bp[2]) || (!bp[3]) || (!bp[4]) || (!bp[5]) || (!bp[6]) || (!bp[7]))
		short int i = 0;
		while (i < 8) {
			BP(cpu_num[i], true);
			usleep(200);
			i++;
		}
		return 2;
	}
	return 0;
}
Usage FormatProc() {
	Usage t;
	string cpu_num;
	int cpu_user, cpu_nice, cpu_system, cpu_idle, cpu_iowait, cpu_irq, cpu_softirq, cpu_steal, cpu_guest, cpu_guest_nice;
	int cpu_user_0, cpu_nice_0, cpu_system_0, cpu_idle_0, cpu_iowait_0, cpu_irq_0, cpu_softirq_0, cpu_steal_0, cpu_guest_0, cpu_guest_nice_0;
	int cpu_user_1, cpu_nice_1, cpu_system_1, cpu_idle_1, cpu_iowait_1, cpu_irq_1, cpu_softirq_1, cpu_steal_1, cpu_guest_1, cpu_guest_nice_1;
	int cpu_user_2, cpu_nice_2, cpu_system_2, cpu_idle_2, cpu_iowait_2, cpu_irq_2, cpu_softirq_2, cpu_steal_2, cpu_guest_2, cpu_guest_nice_2;
	int cpu_user_3, cpu_nice_3, cpu_system_3, cpu_idle_3, cpu_iowait_3, cpu_irq_3, cpu_softirq_3, cpu_steal_3, cpu_guest_3, cpu_guest_nice_3;
	int cpu_user_4, cpu_nice_4, cpu_system_4, cpu_idle_4, cpu_iowait_4, cpu_irq_4, cpu_softirq_4, cpu_steal_4, cpu_guest_4, cpu_guest_nice_4;
	int cpu_user_5, cpu_nice_5, cpu_system_5, cpu_idle_5, cpu_iowait_5, cpu_irq_5, cpu_softirq_5, cpu_steal_5, cpu_guest_5, cpu_guest_nice_5;
	int cpu_user_6, cpu_nice_6, cpu_system_6, cpu_idle_6, cpu_iowait_6, cpu_irq_6, cpu_softirq_6, cpu_steal_6, cpu_guest_6, cpu_guest_nice_6;
	int cpu_user_7, cpu_nice_7, cpu_system_7, cpu_idle_7, cpu_iowait_7, cpu_irq_7, cpu_softirq_7, cpu_steal_7, cpu_guest_7, cpu_guest_nice_7;
	string proc = "/proc/stat";
	const char *p = proc.data();
	char dcin_det_val[2000];
	int fd;
	if((fd = open(p, O_RDONLY | O_NONBLOCK)) != -1) {
		memset(dcin_det_val, 0, sizeof(dcin_det_val));
		read(fd, dcin_det_val, sizeof(dcin_det_val));
	} else {
		CipLogOutput(0, "can not read proc");
		exit(0);
	}
	short int num = 0;
	while (1) {
		string cpu[9];
		string l;
		string m;
		string n;
		string cpunum = "0";
		char che[500];
		// 检查行首
		if (dcin_det_val[num] == 'c') {
			// 检查序号
			if (dcin_det_val[num + 3] == ' ') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user >> cpu_nice >> cpu_system >> cpu_idle >> cpu_iowait >> cpu_irq >> cpu_softirq >> cpu_steal >> cpu_guest >> cpu_guest_nice;
				continue;
			} else if (dcin_det_val[num + 3] == '0') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_0 >> cpu_nice_0 >> cpu_system_0 >> cpu_idle_0 >> cpu_iowait_0 >> cpu_irq_0 >> cpu_softirq_0 >> cpu_steal_0 >> cpu_guest_0 >> cpu_guest_nice_0;
				continue;
			} else if (dcin_det_val[num + 3] == '1') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_1 >> cpu_nice_1 >> cpu_system_1 >> cpu_idle_1 >> cpu_iowait_1 >> cpu_irq_1 >> cpu_softirq_1 >> cpu_steal_1 >> cpu_guest_1 >> cpu_guest_nice_1;
				continue;
			} else if (dcin_det_val[num + 3] == '2') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_2 >> cpu_nice_2 >> cpu_system_2 >> cpu_idle_2 >> cpu_iowait_2 >> cpu_irq_2 >> cpu_softirq_2 >> cpu_steal_2 >> cpu_guest_2 >> cpu_guest_nice_2;
				continue;
			} else if (dcin_det_val[num + 3] == '3') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						// int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_3 >> cpu_nice_3 >> cpu_system_3 >> cpu_idle_3 >> cpu_iowait_3 >> cpu_irq_3 >> cpu_softirq_3 >> cpu_steal_3 >> cpu_guest_3 >> cpu_guest_nice_3;
				continue;
			} else if (dcin_det_val[num + 3] == '4') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						// int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_4 >> cpu_nice_4 >> cpu_system_4 >> cpu_idle_4 >> cpu_iowait_4 >> cpu_irq_4 >> cpu_softirq_4 >> cpu_steal_4 >> cpu_guest_4 >> cpu_guest_nice_4;
				continue;
			} else if (dcin_det_val[num + 3] == '5') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						// int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_5 >> cpu_nice_5 >> cpu_system_5 >> cpu_idle_5 >> cpu_iowait_5 >> cpu_irq_5 >> cpu_softirq_5 >> cpu_steal_5 >> cpu_guest_5 >> cpu_guest_nice_5;
				continue;
			} else if (dcin_det_val[num + 3] == '6') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						// int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_6 >> cpu_nice_6 >> cpu_system_6 >> cpu_idle_6 >> cpu_iowait_6 >> cpu_irq_6 >> cpu_softirq_6 >> cpu_steal_6 >> cpu_guest_6 >> cpu_guest_nice_6;
				continue;
			} else if (dcin_det_val[num + 3] == '7') {
				int x = 0;
				while (1) {
					// n = dcin_det_val[num];
					//直到行尾换行符跳出循环
					if (dcin_det_val[num] != '\n') {
						// int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x - 1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_7 >> cpu_nice_7 >> cpu_system_7 >> cpu_idle_7 >> cpu_iowait_7 >> cpu_irq_7 >> cpu_softirq_7 >> cpu_steal_7 >> cpu_guest_7 >> cpu_guest_nice_7;
				continue;
			} else {
				break;
			}
		} else if (dcin_det_val[num] == 'i') {
			break;
		} else {
			num++;
			continue;
		}
	}
	t.idle_time[0] = cpu_idle + cpu_iowait;
	t.idle_time[1] = cpu_idle_0 + cpu_iowait_0;
	t.idle_time[2] = cpu_idle_1 + cpu_iowait_1;
	t.idle_time[3] = cpu_idle_2 + cpu_iowait_2;
	t.idle_time[4] = cpu_idle_3 + cpu_iowait_3;
	t.idle_time[5] = cpu_idle_4 + cpu_iowait_4;
	t.idle_time[6] = cpu_idle_5 + cpu_iowait_5;
	t.idle_time[7] = cpu_idle_6 + cpu_iowait_6;
	t.idle_time[8] = cpu_idle_7 + cpu_iowait_7;

	t.total_time[0] = cpu_user + cpu_nice + cpu_system + cpu_idle + cpu_iowait + cpu_irq + cpu_softirq + cpu_steal + cpu_guest + cpu_guest_nice;
	t.total_time[1] = cpu_user_0 + cpu_nice_0 + cpu_system_0 + cpu_idle_0 + cpu_iowait_0 + cpu_irq_0 + cpu_softirq_0 + cpu_steal_0 + cpu_guest_0 + cpu_guest_nice_0;
	t.total_time[2] = cpu_user_1 + cpu_nice_1 + cpu_system_1 + cpu_idle_1 + cpu_iowait_1 + cpu_irq_1 + cpu_softirq_1 + cpu_steal_1 + cpu_guest_1 + cpu_guest_nice_1;
	t.total_time[3] = cpu_user_2 + cpu_nice_2 + cpu_system_2 + cpu_idle_2 + cpu_iowait_2 + cpu_irq_2 + cpu_softirq_2 + cpu_steal_2 + cpu_guest_2 + cpu_guest_nice_2;
	t.total_time[4] = cpu_user_3 + cpu_nice_3 + cpu_system_3 + cpu_idle_3 + cpu_iowait_3 + cpu_irq_3 + cpu_softirq_3 + cpu_steal_3 + cpu_guest_3 + cpu_guest_nice_3;
	t.total_time[5] = cpu_user_4 + cpu_nice_4 + cpu_system_4 + cpu_idle_4 + cpu_iowait_4 + cpu_irq_4 + cpu_softirq_4 + cpu_steal_4 + cpu_guest_4 + cpu_guest_nice_4;
	t.total_time[6] = cpu_user_5 + cpu_nice_5 + cpu_system_5 + cpu_idle_5 + cpu_iowait_5 + cpu_irq_5 + cpu_softirq_5 + cpu_steal_5 + cpu_guest_5 + cpu_guest_nice_5;
	t.total_time[7] = cpu_user_6 + cpu_nice_6 + cpu_system_6 + cpu_idle_6 + cpu_iowait_6 + cpu_irq_6 + cpu_softirq_6 + cpu_steal_6 + cpu_guest_6 + cpu_guest_nice_6;
	t.total_time[8] = cpu_user_7 + cpu_nice_7 + cpu_system_7 + cpu_idle_7 + cpu_iowait_7 + cpu_irq_7 + cpu_softirq_7 + cpu_steal_7 + cpu_guest_7 + cpu_guest_nice_7;

	return t;
}
bool BP(short int cpu_num, bool bp) {
	if (cpu_num != 9) {
		string core_num = "/sys/bus/cpu/devices/cpu" + to_string(cpu_num) + "/online";
		if (bp) {
			short int r;
			const char *p = core_num.data();
			string c = ReadSys(p);
			r = stoi(c);
			if (r == 1) {
				return false;
			} else {
				// p环节
				bool bp = WriteSysCpuOnline(p, false);

				return bp;
			}
		} else {
			short int r;
			const char *p = core_num.data();
			string c = ReadSys(p);

			r = stoi(c);
			if (r == 0) {
				return false;
			} else {
				// b环节
				bool bp = WriteSysCpuOnline(p, true);

				return bp;
			}
		}
	} else {
		return false;
	}
	return false;
}
string ReadSys(const char *file_name) {
	// 此函数用于读取 sys 内节点
	char dcin_det_val[8];
	// char dcin_det_val[32];
	int fd;

	if((fd = open(file_name, O_RDONLY | O_NONBLOCK)) != -1) {
		memset(dcin_det_val, 0, sizeof(dcin_det_val));
		read(fd, dcin_det_val, sizeof(dcin_det_val));
		close(fd);
	} else {
		CipLogOutput(0, "Open file fail");
		exit(0);
	}
	string r = dcin_det_val;
	return r;
}
bool WriteSysCpuOnline(const char *file_name, bool ws) {
	//此函数用于读写 cpu online 节点
	int dcin_det_val[1];
	dcin_det_val[0] = 0;
	int fd;
	if((fd = open(file_name, O_WRONLY | O_NONBLOCK)) != -1) {
		char on[] = "1";
		char off[] = "0";
		if (ws) {
			//往节点fd写入1
			write(fd, off, sizeof(on));
		} else {
			//往节点fd写入0
			write(fd, on, sizeof(off));
		}
		memset(dcin_det_val, 0, sizeof(dcin_det_val));
		close(fd);
		return true;
	} else {
		CipLogOutput(0, "Open file fail");
		return false;
		exit(0);
	}
	return false;
}
int CipLogOutput(short int level, string detail) {
	if (LC == 1) {
		time_t now = time(0);
		char *datatime = ctime(&now);
		string mark;
		if (level == 0) {
			mark = "Error";
		} else if (level == 1) {
			mark = "Warn";
		} else if (level == 2) {
			mark = "Info";
		}
		ofstream ciplog;
		ciplog.open("/sdcard/Android/CIP.log", ios::out | ios::app);
		ciplog << datatime << " " << mark << ":" << detail << endl;
		ciplog.close();
	} else {
		return 0;
	}
	return 0;
}
SdcardValue ExternalPparameter(string EP[30]) {
	SdcardValue cip;
	if (((EP[1].compare("AllCoreOpen")) == 0) || ((EP[1].compare("aco")) == 0)) {
		if ((EP[2].compare("1")) == 0) {
			CipLogOutput(1, "AllCoreOpen");
			short int i = 0;
			while (i < 8) {
				BP(i, true);
				i++;
			}
		} else if ((EP[2].compare("0")) == 0) {
			CipLogOutput(1, "AllCoreOff");
			short int i = 0;
			while (i < 8) {
				BP(i, false);
				i++;
			}
		}
		cip.CIP = "cipShell";
		return cip;
	} else if (((EP[1].compare("Core")) == 0) || ((EP[1].compare("c")) == 0)) {
		short int a = 0;
		while (a < 8) {
			if ((EP[2].compare(to_string(a))) == 0) {
				if ((EP[3].compare("1")) == 0) {
					CipLogOutput(1, "Core" + to_string(a) + "Open");
					BP(a, true);
				} else if ((EP[3].compare("0")) == 0) {
					CipLogOutput(1, "Core" + to_string(a) + "Off");
					BP(a, false);
				}
			}
			a++;
		}
		cip.CIP = "cipShell";
		return cip;
	} else if ((EP[1].compare("0")) == 0) {
		cip.CIP = EP[4];
		cip.LogCreate = stoi(EP[5]);
		cip.Take = stoi(EP[6]);
		cip.Rate = stoi(EP[7]);
		cip.Wait = stoi(EP[8]);
		cip.Algorithm = EP[9];
		cip.IdlePlan = stoi(EP[10]);
		cip.I_P_cpu[0] = stoi(EP[11]);
		cip.I_P_cpu[1] = stoi(EP[12]);
		cip.I_P_cpu[2] = stoi(EP[13]);
		cip.I_P_cpu[3] = stoi(EP[14]);
		cip.I_P_cpu[4] = stoi(EP[15]);
		cip.I_P_cpu[5] = stoi(EP[16]);
		cip.I_P_cpu[6] = stoi(EP[17]);
		cip.I_P_cpu[7] = stoi(EP[18]);
		cip.I_P_cpu[8] = stoi(EP[19]);
		cip.Occupancy = stoi(EP[20]);
		cip.O_cpu[0] = stoi(EP[21]);
		cip.O_cpu[1] = stoi(EP[22]);
		cip.O_cpu[2] = stoi(EP[23]);
		cip.O_cpu[3] = stoi(EP[24]);
		cip.O_cpu[4] = stoi(EP[25]);
		cip.O_cpu[5] = stoi(EP[26]);
		cip.O_cpu[6] = stoi(EP[27]);
		cip.O_cpu[7] = stoi(EP[28]);
		cip.O_cpu[8] = stoi(EP[29]);
		if (cip.LogCreate == 1) {
			LC = 1;
		}
		return cip;
	} else if ((EP[1].compare("Author")) == 0) {
		cout << "                                          " << endl;
		cout << "Author: RBJ                               " << endl;
		cout << "                                          " << endl;
		cout << "R R R R R R   B B B B B B        J J J J J" << endl;
		cout << "R          R  B          B    _______   Q " << endl;
		cout << "R           R B           B  | R B J |  Q " << endl;
		cout << "R R          RB           B  |_______|  2 " << endl;
		cout << "R  R         RB          B              4 " << endl;
		cout << "R   R       R B B      B                9 " << endl;
		cout << "R    R    R   B   B  B                  1 " << endl;
		cout << "R     R R     B     B                   0 " << endl;
		cout << "R      R      B       B   JJJ           0 " << endl;
		cout << "R       R     B         B  J            1 " << endl;
		cout << "R        R    B           BJ            6 " << endl;
		cout << "R         R   B           BJ            5 " << endl;
		cout << "R          R  B           BJ            7 " << endl;
		cout << "R          R  B           B J          J  " << endl;
		cout << "R          R  B B B B B B B  J J J J J    " << endl;
		cout << "                                          " << endl;
		cip.CIP = "cipShell";
		return cip;
	} else {
		cip.CIP = "cipShell";
		return cip;
	}
	cip.CIP = "cipShell";
	return cip;
}
