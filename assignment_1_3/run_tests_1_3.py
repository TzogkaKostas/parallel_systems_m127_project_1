import subprocess
import matplotlib.pyplot as plt
from pathlib import Path
import os
from os.path import abspath

def run_executable(executable, m, n, num_of_threads, schedule):
	arguments = ['-m', str(m), '-n', str(n), '-t', str(num_of_threads)]

	print('export OMP_SCHEDULE="' + schedule + '"; ', executable, ' '.join(arguments))
	result = subprocess.run([executable] + arguments, capture_output=True, text=True)

	if result.returncode != 0:
		print("Error: ", executable, arguments)

	return result.stdout
	

def parse_output(splitlines):
	num_of_threads = 1
	for line in splitlines:
		splits = line.split(':')
		if splits[0] == "rows_M":
			rows_M = int(splits[1])
		if splits[0] == "cols_N":
			rows_N = int(splits[1])
		elif splits[0] == "Number of Threads":
			num_of_threads = int(splits[1])
		elif splits[0] == "Execution time":
			execution_time = float(splits[1].split()[0])
		elif splits[0] == "Scheduling type":
			scheduling_type = splits[1]


	return num_of_threads, rows_M, rows_N, execution_time, scheduling_type

def run_tests(executables, matrix_sizes, num_of_threads_list, schedules):
	results = [['m', 'n', 'Threads', 'Schedule Type', 'Execution Time']]
	for (m, n) in matrix_sizes:
		for num_of_threads in num_of_threads_list:
			for schedule in schedules:
				os.environ["OMP_SCHEDULE"] = schedule
				output_pthreads = run_executable(executables[0], m, n, num_of_threads, schedule)
				num_of_threads, rows_M, rows_N, execution_time, scheduling_type = parse_output(output_pthreads.splitlines())
				print(execution_time, "secs")

				results.append([rows_M, rows_N, num_of_threads, schedule, execution_time])
	
	return results
			
				
def plot_table(data, filename, display_on_screen=False):
	plt.figure(figsize=(10, 12))
	plt.axis('off')
	plt.table(cellText=data, loc='center', cellLoc='center')
	fig = plt.figure(1)
	Path("./results").mkdir(parents=True, exist_ok=True)
	fig.savefig(filename, dpi=300)
	if display_on_screen:
		plt.show()
	print("Results have been saved to " + abspath(filename))





executables = ['./matrix_vec_mult_omp']
matrix_sizes = [(10000, 1000), (20000, 2000), (30000, 3000), (40000, 4000)]
num_of_threads_list = [2, 4, 8, 16, 32]
schedules = ['static', 'guided', 'dynamic']

results = run_tests(executables, matrix_sizes, num_of_threads_list, schedules)
plot_table(results, "./results/matrix_vec_mult_omp.png")
