import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *


def run_executable(executable, linear_system_size, num_of_threads, use_parallel_algorithm, min_allowed_arr_size, attempt):
	if use_parallel_algorithm:
		arguments = ['-n', str(linear_system_size), '-p', '-t', str(num_of_threads), '-s', str(min_allowed_arr_size)]
	else:
		arguments = ['-n', str(linear_system_size)]

	if attempt == 0:
		print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	num_of_threads = 1
	array_size = 0
	use_parallel_algorithm = ""
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Array size:":
			array_size = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Algorithm":
			use_parallel_algorithm = splits[1]
		elif splits[0] == "Execution time":
			exec_time = float(splits[1].split()[0])


	return num_of_threads, array_size, use_parallel_algorithm, exec_time

def run_experiments(executable, linear_system_size, num_of_threads, use_parallel_algorithm, min_allowed_arr_size):
	exec_times = []
	for i in range(g_REPEATS):
		output_pthreads = run_executable(executable, linear_system_size, num_of_threads, use_parallel_algorithm, min_allowed_arr_size, i)
		threads, size, flag, exec_time_i = parse_output(output_pthreads.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, array_sizes, num_of_threads_list, min_allowed_arr_sizes):
	results = [['Linear System size', 's', 'Threads',
			  	'Execution Time - Serial',
			 	'Execution Time - OpenMP', 'Speedup - OpenMP', 'Efficiency - OpenMP']]
	
	serial_exec_time = None
	for array_size in array_sizes:
		run_serial = True
		for min_allowed_arr_size in min_allowed_arr_sizes:
			for num_of_threads in num_of_threads_list:
				if num_of_threads == 1 and run_serial == True:
					exec_time = run_experiments(executables[0], array_size, num_of_threads, False, None)
					print_execution_time(exec_time)
					serial_exec_time = exec_time
					run_serial = False
				else:
					exec_time = 0

				exec_time2 = run_experiments(executables[0], array_size, num_of_threads, True, min_allowed_arr_size)
				print_execution_time(exec_time2)
				speedup2 = safe_division(serial_exec_time, exec_time2)
				efficiency2 = speedup2/num_of_threads

				results.append(['{:.2e}'.format(array_size), min_allowed_arr_size, num_of_threads,
								str(exec_time),
								str(exec_time2), str(speedup2), str(efficiency2)])
	
	return results



g_executables = ['./merge_sort']
g_array_sizes = [10000000*(10**i) for i in range(2)]
# g_array_sizes = [10000000*(10**i) for i in range(1)]
# g_array_sizes = [100, 200]
g_num_of_threads_list = [1, 2, 4, 8, 16]
g_min_allowed_arr_sizes = [0, 250, 1000]

results = run_tests(g_executables, g_array_sizes, g_num_of_threads_list, g_min_allowed_arr_sizes)
plot_table(results, "./output/assignment_1_7.png", (10, 8))
