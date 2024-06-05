import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *


def run_executable(executable, iterations, num_of_threads, attempt):
	arguments = ['-i', str(iterations), '-p', str(num_of_threads)]

	if attempt == 0:
		print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Number of iterations":
			num_of_iterations = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Sum using mutexes" or splits[0] == "Sum using fatomic":
			total_sum = int(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_threads, num_of_iterations, total_sum, execution_time

def run_experiments(executable, iterations, num_of_threads):
	exec_times = []
	for i in range(g_REPEATS):
		output_mutex = run_executable(executable, iterations, num_of_threads, i)
		threads, num_of_iters, total_sum, exec_time_i = parse_output(output_mutex.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, iterations_list, num_of_threads_list):
	results = [['Iterations', 'Threads', 'Execution Time using Mutexes', 'Execution Time using fatomic']]
	for iterations in iterations_list:
		for num_of_threads in num_of_threads_list:
			exec_time = run_experiments(executables[0], iterations, num_of_threads)
			print_execution_time(exec_time)

			exec_time2 = run_experiments(executables[1], iterations, num_of_threads)
			print_execution_time(exec_time2)

			results.append([iterations, num_of_threads, exec_time, exec_time2])
	
	return results




g_executables = ['./sum_mutex', './sum_fatomic']
g_iterations_list = [1000000*(10**i) for i in range(4)] 
g_num_of_threads_list = [1, 2, 4, 8]

g_iterations_list = [10000] 
g_num_of_threads_list = [1, 2, 4, 8]


results = run_tests(g_executables, g_iterations_list, g_num_of_threads_list)
plot_table(results, "./output/assignment_1_5.png", (10, 6))
