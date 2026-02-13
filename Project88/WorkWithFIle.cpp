#include "WorkWithFIle.h"

void WorkWithFIle::writeToFile(std::counting_semaphore<2>& sem, std::mutex& flag, int threadNum, int iterationsNum)
{
	for (int i = 0; i < iterationsNum; i++)
	{
		std::string line = "Thread #" + std::to_string(threadNum) + " iteration number "
			+ std::to_string(i) + "\n";
		sem.acquire();
		{
			std::lock_guard<std::mutex> lock(flag);
			std::ofstream file(filename, std::ios::app);
			if (file.is_open())
			{
				file << line;
				file.flush();
				std::cout << "Thread #" << threadNum << " is writing iteration number " << i << std::endl;

			}
			else
			{
					std::cout << "Unable to open file: " << filename << std::endl;
			}
		}
		sem.release();
	}
}

void WorkWithFIle::readFromFile(std::mutex& flag)
{
	std::ifstream file(filename);
	if (file.is_open())
	{
		std::string line;
		while (std::getline(file, line))
		{
			{
				std::lock_guard<std::mutex> lock(flag);
				std::cout << "Reading from file: " << line << std::endl;
			}
		}
		file.close();
	}
	else
	{
		{
			std::lock_guard<std::mutex> lock(flag);
			std::cout << "Unable to open file: " << filename << std::endl;
		}
	}
}
