/*
 * Ava Info Conseils
 *
 * Author: Yuanzhe Hu
 * Contact: yuanzhehu2024@gmail.com
 *
 * Copyright (c) 2026 Yuanzhe Hu
 *
 * SPDX-License-Identifier: MIT
 */

#include <condition_variable>
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <system_error>
#include <thread>

class StartGate
{
public:
	 explicit StartGate(int participant_count)
		 : participant_count_(participant_count)
	{
	}

	void arrive_and_wait()
	{
		std::unique_lock<std::mutex> lock(mutex_);
		--participant_count_;

		if (participant_count_ == 0)
		{
			condition_.notify_all();
			return;
		}

		condition_.wait(lock, [this] { return participant_count_ == 0; });
	}

private:
	int participant_count_;
	std::mutex mutex_;
	std::condition_variable condition_;
};

std::mutex device_mutex;
std::mutex network_mutex;
StartGate start_gate(2);

void device_worker()
{
	std::cout << "Device worker: locking device mutex...\n";
	std::unique_lock<std::mutex> device_lock(device_mutex);

	std::cout << "Device worker: waiting before locking network mutex...\n";
	start_gate.arrive_and_wait();

	std::cout << "Device worker: locking network mutex...\n";
	std::unique_lock<std::mutex> network_lock(network_mutex);

	std::cout << "Device worker: updating device state.\n";
}

void network_worker()
{
	std::cout << "Network worker: locking network mutex...\n";
	std::unique_lock<std::mutex> network_lock(network_mutex);

	std::cout << "Network worker: waiting before locking device mutex...\n";
	start_gate.arrive_and_wait();

	std::cout << "Network worker: locking device mutex...\n";
	std::unique_lock<std::mutex> device_lock(device_mutex);

	std::cout << "Network worker: sending device state.\n";
}

int main()
{
	try
	{
		std::thread device_thread(device_worker);
		std::thread network_thread(network_worker);

		device_thread.join();
		network_thread.join();
	}
	catch (const std::system_error& error)
	{
		std::cerr << "Error: failed to create worker threads: "
				  << error.what() << '\n';
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
