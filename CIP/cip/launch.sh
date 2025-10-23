#!/system/bin/sh
MODDIR=${0%/*}
# 此脚本用于保持CIP运行 以及B/P CIP
CONF=/sdcard/Android
PROCESS()
{
	ps -ef | grep "cip" | grep -v grep | wc -l
	# 判断cip运行状态
}
filesize=`ls -l $CONF/CIP.log | awk '{ print $5 }'`
while :
do
	if [[ ! -f $MODDIR/disable ]]; then
		# 读取变量
		while read line;do
			eval "$line"
		done < $CONF/CIP.conf
		# 运行cip
		if [[ $(PROCESS) -eq 0 ]]; then
			nohup cip 0 0 0 $CIP $LogCreate $Take $Rate $Wait $Algorithm $IdlePlan $I_P_cpu $I_P_cpu0 $I_P_cpu1 $I_P_cpu2 $I_P_cpu3 $I_P_cpu4 $I_P_cpu5 $I_P_cpu6 $I_P_cpu7 $Occupancy $O_cpu $O_cpu0 $O_cpu1 $O_cpu2 $O_cpu3 $O_cpu4 $O_cpu5 $O_cpu6 $O_cpu7 &
		fi
	else
		# 如果模块目录含有disable文件 则 终止cip
		if [[ $(PROCESS) -ne 0 ]]; then
			kill -9 $(ps -ef | grep cip | grep -v grep | awk '{ print $2 }')
		fi
		rm -rf $CONF/CIP.log
		nohup cip AllCoreOpen 1
	fi
	sleep 0.5s
done