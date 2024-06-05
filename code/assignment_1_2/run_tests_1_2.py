import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *


def run_executable(executable, m, n, p, num_of_threads, attempt):
	arguments = ['-m', str(m), '-n', str(n), '-p', str(p), '-t', str(num_of_threads)]

	if attempt == 0:
		print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	num_of_threads = 1
	size_M = size_N = size_P = 0
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "size_M":
			size_M = int(splits[1])
		if splits[0] == "size_N":
			size_N = int(splits[1])
		if splits[0] == "size_P":
			size_P = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])


	return num_of_threads, size_M, size_N, size_P, execution_time

def run_experiments(executable, m, n, p, num_of_threads):
	exec_times = []
	for i in range(g_REPEATS):
		output = run_executable(executable, m, n, p, num_of_threads, i)
		print(output)
		threads, size_M, size_N, size_P, exec_time_i = parse_output(output.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, matrix_sizes, num_of_threads_list):
	results = [['m', 'n', 'p', 'Threads', 
			 	'Execution Time', 'Execution Time - false sharing',
				'Speedup', 'Speedup - false sharing',
				'Efficiency', 'Efficiency - false sharing']]
	
	for (m, n, p) in matrix_sizes:
		for num_of_threads in num_of_threads_list:
			exec_time = run_experiments(executables[0], m, n, p, num_of_threads)
			print_execution_time(exec_time)

			exec_time2 = run_experiments(executables[1], m, n, p, num_of_threads)
			print_execution_time(exec_time2)
			if num_of_threads == 1:
				serial_time, serial_time2 = exec_time, exec_time2

			speedup = safe_division(serial_time, exec_time)
			efficiency = speedup/num_of_threads

			speedup2 = safe_division(serial_time2, exec_time2)
			efficiency2 = speedup2/num_of_threads

			results.append([m, n, p, num_of_threads, exec_time, exec_time2, speedup, speedup2, efficiency, efficiency2])
	
	return results




g_executables = ['./matrix_mult_pthreads', './false_sharing_matrix_mult_pthreads']
g_matrix_sizes = [(8000, 8000, 80), (8000, 8000, 1), (8000, 8000, 2), (8000, 8000, 4), (8000, 8000, 8),
				 (8, 8000000, 1), (8, 8000000, 2), (8, 8000000, 4), (8, 8000000, 8)]
g_num_of_threads_list = [1, 2, 4, 8]

# g_matrix_sizes = [(1000, 1000, 2)]
# g_num_of_threads_list = [1, 2, 4 , 8]

results = run_tests(g_executables, g_matrix_sizes, g_num_of_threads_list)
plot_table(results, "./output/assignment_1_2.png", (10, 8))
