import subprocess
import sys, os
sys.path.append(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from common.common_functions import *


def run_executable(executable, keys, operations, s_ops, i_ops, num_of_threads, attempt):
	if i_ops > 0:
		arguments = ['-k', str(keys), '-o', str(operations), '-s', str(s_ops), '-i', str(i_ops), '-p', str(num_of_threads)]
	else:
		arguments = ['-k', str(keys), '-o', str(operations), '-s', str(s_ops), '-p', str(num_of_threads)]

	if attempt == 0:
		print(executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "Elapsed time":
			execution_time = float(f"{float(splits[1].split()[0]):.2e}")


	return execution_time

def run_experiments(executable, keys, operations, s_ops, i_ops, num_of_threads):
	exec_times = []
	for i in range(g_REPEATS):
		output = run_executable(executable, keys, operations, s_ops, i_ops, num_of_threads, i)
		exec_time_i = parse_output(output.splitlines())
		exec_times.append(exec_time_i)

	avg_exec_time = sum(exec_times)/len(exec_times)

	return avg_exec_time

def run_tests(executables, args_list, num_of_threads_list):
	results = [['Member operations (%)', 'Threads', 'Execution Time with Readers First', 'Execution Time with Writers First']]
	for (keys, operations, s_ops, i_ops) in args_list:
		for num_of_threads in num_of_threads_list:
			exec_time = run_experiments(executables[0], keys, operations, s_ops, i_ops, num_of_threads)
			print_execution_time(exec_time)

			exec_time2 = run_experiments(executables[1], keys, operations, s_ops, i_ops, num_of_threads)
			print_execution_time(exec_time2)

			results.append([s_ops, num_of_threads, exec_time, exec_time2])
	
	return results


g_executables = ['./pth_ll_rwl_readers', './pth_ll_rwl_writers']
g_args_list = [(1000, 5000000, 0.999, 0.0), (1000, 5000000, 0.95, 0.0), (1000, 5000000, 0.9, 0.0)]
g_num_of_threads_list = [2, 4, 8, 16, 32]

# g_args_list = [(1000, 500000, 0.999, 0.0005), (1000, 500000, 0.95, 0.02), (1000, 500000, 0.9, 0.05)]
# g_args_list = [(1000, 500, 0.999, 0.0), (1000, 500, 0.95, 0.0), (1000, 500, 0.9, 0.0)]

results = run_tests(g_executables, g_args_list, g_num_of_threads_list)
plot_table(results, "./output/assignment_1_4.png", (10, 6))
