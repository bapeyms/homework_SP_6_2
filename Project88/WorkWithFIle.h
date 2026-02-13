#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <mutex>
#include <semaphore>

class WorkWithFIle
{
	const std::string filename;
public:
	WorkWithFIle(const std::string& f) : filename(f) {}
	void writeToFile(std::counting_semaphore<2>& sem, std::mutex& flag, int threadNum, int iterationsNum);
	void readFromFile(std::mutex& flag);
};

