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
		elif splits[0] == "Gauss elimination elapsed time":
			gauss_exec_time = float(splits[1].split()[0])
		elif splits[0] == "Back substitution elapsed time":
			sub_exec_time = float(splits[1].split()[0])


	return num_of_threads, linear_system_size, use_parallel_algorithm, gauss_exec_time, sub_exec_time

def run_experiments(executable, linear_system_size, num_of_threads, use_parallel_algorithm):
	gauss_exec_times = []
	sub_exec_time = []
	for i in range(g_REPEATS):
		output_pthreads = run_executable(executable, linear_system_size, num_of_threads, use_parallel_algorithm, i)
		threads, size, flag, gauss_exec_time_i, sub_exec_time_i = parse_output(output_pthreads.splitlines())
		gauss_exec_times.append(gauss_exec_time_i)
		sub_exec_time.append(sub_exec_time_i)

	avg_gauss_exec_times = sum(gauss_exec_times)/len(gauss_exec_times)
	avg_sub_exec_time = sum(sub_exec_time)/len(sub_exec_time)

	return avg_gauss_exec_times, avg_sub_exec_time

def run_tests(executables, linear_system_sizes, num_of_threads_list):
	results = [['Linear System size', 'Threads',
			  	'Gauss elimination exec Time - Serial', 'Back substitution exec Time - Serial',
			 	'Gauss elimination exec Time - OpenMP', 'Back substitution exec Time - OpenMP',
				'Gauss elimination speedup - OpenMP', 'Back substitution speedup - OpenMP',
				'Gauss elimination efficiency - OpenMP', 'Back substitution efficiency - OpenMP']]
	serial_gauss_exec_time = 0
	serial_sub_exec_time = 0
	for linear_system_size in linear_system_sizes:
		for num_of_threads in num_of_threads_list:
			if num_of_threads == 1:
				gauss_exec_time, sub_exec_time = run_experiments(executables[0], linear_system_size, num_of_threads, False)
				print("Avg time of %d executions: Gauss elimination:%f secs - Back substitution %f" %
		  					(g_REPEATS, round(gauss_exec_time, 6), round(sub_exec_time, 6) ))
				serial_gauss_exec_time = gauss_exec_time
				serial_sub_exec_time = sub_exec_time
			else:
				gauss_exec_time, sub_exec_time = 0, 0

			gauss_exec_time2, sub_exec_time2 = run_experiments(executables[0], linear_system_size, num_of_threads, True)
			print("Avg time of %d executions: Gauss elimination:%f secs - Back substitution %f" %
		  					(g_REPEATS, round(gauss_exec_time2, 6), round(sub_exec_time2, 6) ))
			speedup_gauss2 = serial_gauss_exec_time/gauss_exec_time2
			efficiency_gauss2 = speedup_gauss2/num_of_threads

			speedup_sub2 = serial_sub_exec_time/sub_exec_time2
			efficiency_sub2 = speedup_sub2/num_of_threads

			results.append([linear_system_size, num_of_threads,
				   	gauss_exec_time, sub_exec_time,
					gauss_exec_time2, sub_exec_time2,
					speedup_gauss2, speedup_sub2,
					efficiency_gauss2, efficiency_sub2])
	
	return results



g_executables = ['./linear_system_solver']
g_linear_system_sizes = [5000, 10000, 20000]
# g_linear_system_sizes = [50, 100, 200]
g_num_of_threads_list = [1, 2, 4, 8]

results = run_tests(g_executables, g_linear_system_sizes, g_num_of_threads_list)
plot_table(results, "./output/assignment_1_6.png", (10, 8))
