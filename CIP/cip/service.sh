#!/system/bin/sh
MODDIR=${0%/*}
CONF=/sdcard/Android
# 判断配置文件是否存在
until [[ $(getprop sys.boot_completed) -eq 1 ]]; do
	sleep 2s
done
# 等待系统启动完毕
sdcard_io()
{
	local testio="/sdcard/Android/.test"
	touch $testio
	while [[ ! -f $testio ]]; do
		touch $testio
		sleep 1
	done
	rm $testio
	# 读写测试
}
PROCESS()
{
	ps -ef | grep "launch.sh" | grep -v grep | wc -l
	# 获取launch.sh运行状态
}
sdcard_io
[[ ! -f /sdcard/Android/CIP.conf ]] && cp -af $MODDIR/CIP.conf /sdcard/Android/
chmod 0777 /system/bin/cip
chown root:shell /system/bin/cip
until [[ $(PROCESS) -ne 0 ]]; do
	nohup cip AllCoreOpen 1
	nohup sh $MODDIR/launch.sh &
	sleep 2s
done
