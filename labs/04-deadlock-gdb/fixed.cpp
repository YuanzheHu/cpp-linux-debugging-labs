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

#include <cstdlib>
#include <iostream>
#include <mutex>
#include <system_error>
#include <thread>

std::mutex device_mutex;
std::mutex network_mutex;

void lock_device_and_network(std::unique_lock<std::mutex>& device_lock,
							 std::unique_lock<std::mutex>& network_lock)
{
	// Every worker acquires the mutexes in this same order.
	device_lock.lock();
	network_lock.lock();
}

void device_worker()
{
	std::cout << "Device worker: acquiring both mutexes...\n";
	std::unique_lock<std::mutex> device_lock(device_mutex, std::defer_lock);
	std::unique_lock<std::mutex> network_lock(network_mutex, std::defer_lock);
	lock_device_and_network(device_lock, network_lock);

	std::cout << "Device worker: updating device state.\n";
}

void network_worker()
{
	std::cout << "Network worker: acquiring both mutexes...\n";
	std::unique_lock<std::mutex> device_lock(device_mutex, std::defer_lock);
	std::unique_lock<std::mutex> network_lock(network_mutex, std::defer_lock);
	lock_device_and_network(device_lock, network_lock);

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
