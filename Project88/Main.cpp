#include "WorkWithFIle.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <semaphore>
#include <functional>

std::mutex flag;
std::counting_semaphore<2> sem(2);

int main()
{
	WorkWithFIle file("log.txt");

	std::vector<std::thread> threads;
	for (int i = 0; i < 7; i++)
	{
		threads.emplace_back([&file](std::counting_semaphore<2>& s, std::mutex& m, int threadNum, int iterations) 
			{ file.writeToFile(s, m, threadNum, iterations); }, std::ref(sem), std::ref(flag), i, 3);
	}
	for (auto& t : threads)
	{
		t.join();
	}
	file.readFromFile(flag);
	std::cout << "Finish" << std::endl;
	return 0;
}