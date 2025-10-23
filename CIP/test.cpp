#include <iostream>
#include <string>
#include <fstream>
#include <thread>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <unistd.h>
using namespace std;

int main(int argc, char *argv[]) {
	string core_num = "/proc/stat";
	const char *p = core_num.data();

	char dcin_det_val[2000];
	int fd;

	if((fd = open(p, O_RDONLY | O_NONBLOCK)) != -1) {
		memset(dcin_det_val, 0, sizeof(dcin_det_val));
		read(fd, dcin_det_val, sizeof(dcin_det_val));
		// LOGD("dcin_det_val value[char]: %s\n", dcin_det_val);
	} else {
		// LOGD("open dev fail： fd[%d]\n", fd);
	}

	short int num = 0;
	while (1) {
		string cpu[9];
		string l;
		string m;
		string n;
		int cpunum = 0;
		char che[500];
		l = dcin_det_val[num];
		m = dcin_det_val[num + 3];
		// 检查行首
		if ((l.compare("c")) == 0) {
			// 检查序号
			if ((m.compare(" ")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user >> cpu_nice >> cpu_system >> cpu_idle >> cpu_iowait >> cpu_irq >> cpu_softirq >> cpu_steal >> cpu_guest >> cpu_guest_nice;
			} else if ((m.compare("0")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_0 >> cpu_nice_0 >> cpu_system_0 >> cpu_idle_0 >> cpu_iowait_0 >> cpu_irq_0 >> cpu_softirq_0 >> cpu_steal_0 >> cpu_guest_0 >> cpu_guest_nice_0;
			} else if ((m.compare("1")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_1 >> cpu_nice_1 >> cpu_system_1 >> cpu_idle_1 >> cpu_iowait_1 >> cpu_irq_1 >> cpu_softirq_1 >> cpu_steal_1 >> cpu_guest_1 >> cpu_guest_nice_1;
			} else if ((m.compare("2")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_2 >> cpu_nice_2 >> cpu_system_2 >> cpu_idle_2 >> cpu_iowait_2 >> cpu_irq_2 >> cpu_softirq_2 >> cpu_steal_2 >> cpu_guest_2 >> cpu_guest_nice_2;
			} else if ((m.compare("3")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_3 >> cpu_nice_3 >> cpu_system_3 >> cpu_idle_3 >> cpu_iowait_3 >> cpu_irq_3 >> cpu_softirq_3 >> cpu_steal_3 >> cpu_guest_3 >> cpu_guest_nice_3;
			} else if ((m.compare("4")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_4 >> cpu_nice_4 >> cpu_system_4 >> cpu_idle_4 >> cpu_iowait_4 >> cpu_irq_4 >> cpu_softirq_4 >> cpu_steal_4 >> cpu_guest_4 >> cpu_guest_nice_4;
			} else if ((m.compare("5")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_5 >> cpu_nice_5 >> cpu_system_5 >> cpu_idle_5 >> cpu_iowait_5 >> cpu_irq_5 >> cpu_softirq_5 >> cpu_steal_5 >> cpu_guest_5 >> cpu_guest_nice_5;
			} else if ((m.compare("6")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_6 >> cpu_nice_6 >> cpu_system_6 >> cpu_idle_6 >> cpu_iowait_6 >> cpu_irq_6 >> cpu_softirq_6 >> cpu_steal_6 >> cpu_guest_6 >> cpu_guest_nice_6;
			} else if ((m.compare("7")) == 0) {
				while (1) {
					n = dcin_det_val[num]
						//直到行尾换行符跳出循环
					if ((n.compare("\n")) != 0) {
						int x = 0;
						che[x] = dcin_det_val[num];
						num++;
						x++;
					} else {
						// 将换行符替换为结束符
						che[x-1] = '\0';
						break;
					}
				}
				string strche = che;
				istringstream str(strche);
				// 根据此行数据赋值
				str >> cpu_num >> cpu_user_7 >> cpu_nice_7 >> cpu_system_7 >> cpu_idle_7 >> cpu_iowait_7 >> cpu_irq_7 >> cpu_softirq_7 >> cpu_steal_7 >> cpu_guest_7 >> cpu_guest_nice_7;
			} else {

			}
		} else if ((l.compare("i")) == 0) {
			dcin_det_val[num] = '\0';
			break;
		}
	}
}