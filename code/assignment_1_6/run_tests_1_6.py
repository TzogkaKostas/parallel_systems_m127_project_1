import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.plot_functions import *


def run_executable(executable, linear_system_size, num_of_threads, use_parallel_algorithm, attempt):
	if use_parallel_algorithm:
		arguments = ['-n', str(linear_system_size), '-p', '-t', str(num_of_threads)]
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
	linear_system_size = -1
	use_parallel_algorithm = -1
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Linear System size":
			linear_system_size = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Estimated PI":
			use_parallel_algorithm = float(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_threads, linear_system_size, use_parallel_algorithm, execution_time

def run_experiments(executable, linear_system_size, num_of_threads, use_parallel_algorithm):
	exec_times = []
	for i in range(g_REPEATS):
		output_pthreads = run_executable(executable, linear_system_size, num_of_threads, use_parallel_algorithm, i)
		threads, size, flag, exec_time_i = parse_output(output_pthreads.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, linear_system_sizes, num_of_threads_list):
	results = [['Linear System size', 'Threads', 'Execution Time - Serial', 
			 	'Execution Time - OpenMP', 'Speedup - OpenMP', 'Efficiency - OpenMP']]
	serial_exec_time = 0
	for linear_system_size in linear_system_sizes:
		for num_of_threads in num_of_threads_list:
			if num_of_threads == 1:
				exec_time = run_experiments(executables[0], linear_system_size, num_of_threads, False)
				print_execution_time(exec_time)
				serial_exec_time = exec_time
			else:
				exec_time = 0

			exec_time2 = run_experiments(executables[0], linear_system_size, num_of_threads, True)
			print_execution_time(exec_time2)
			speedup2 = serial_exec_time/exec_time2
			efficiency2 = speedup2/num_of_threads

			
			results.append([linear_system_size, num_of_threads, exec_time, exec_time2, speedup2, efficiency2])
	
	return results



g_executables = ['./gauss_elimination']
g_linear_system_sizes = [5000, 10000, 20000]
g_linear_system_sizes = [500, 1000, 2000]
g_num_of_threads_list = [1, 2, 4, 8, 12]

results = run_tests(g_executables, g_linear_system_sizes, g_num_of_threads_list)
plot_table(results, "./output/assignment_1_6.png", (10, 6))
