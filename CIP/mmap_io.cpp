size_t get_file_size(const char *file_name) {
	struct stat st;
	stat(file_name, &st);
	return st.st_size;
}
string MmapRead(const char *file_name) {
	size_t file_size = get_file_size(file_name);
	// 打开文件
	int fd = open(file_name, O_RDONLY, 0);
	if (fd == -1) {
		CipLogOutput(0, "Error open file for read");
		return 0;
	}
	// 执行 mmap
	void *mmapped_data = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE | MAP_POPULATE, fd, 0);
	if (mmapped_data == MAP_FAILED) {
		close(fd);
		CipLogOutput(0, "Error mmapping the file");
		return 0;
	}
	// 将其内容拷贝到内存缓冲区
	char *ret = new char[file_size];
	memcpy(ret, mmapped_data, file_size);

	// 清理
	int rc = munmap(mmapped_data, file_size);
	if (rc != 0) {
		close(fd);
		CipLogOutput(0, "Error un-mmapping the file");
		return 0;
	}
	close(fd);
	string r(ret, ret + strlen(ret));
	return r;
}
bool MmapWrite(const char *file_name, char *inserted) {
	int fd;
	off_t length;
	char *addr;
	// char *inserted = i;
	fd = open(file_name, O_RDWR | O_TRUNC, 0644);
	if(fd == -1) {
		CipLogOutput(0, "Open file error");
		return false;
	}
	length = lseek(fd, 0, SEEK_END);
	write(fd, "", 1);
	addr = (char *)mmap(NULL, length + strlen(inserted), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	memcpy(addr, inserted, strlen(inserted));
	close(fd);
	munmap((void *)addr, length);
	return true;
}