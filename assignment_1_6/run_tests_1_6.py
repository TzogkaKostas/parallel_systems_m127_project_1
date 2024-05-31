import subprocess
import matplotlib.pyplot as plt
from pathlib import Path
from os.path import abspath


def run_executable(executable, linear_system_size, num_of_threads, use_parallel_algorithm):
	if use_parallel_algorithm:
		arguments = ['-n', str(linear_system_size), '-p', '-t', str(num_of_threads)]
	else:
		arguments = ['-n', str(linear_system_size)]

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

def run_tests(executables, linear_system_sizes, num_of_threads_list):
	results = [['Linear System size', 'Threads', 'Execution Time - Serial', 'Execution Time - OpenMP']]
	for linear_system_size in linear_system_sizes:
		for num_of_threads in num_of_threads_list:
			if num_of_threads == 1:
				output_serial = run_executable(executables[0], linear_system_size, num_of_threads, False)
				threads, size, use_parallel_algorithm, exec_time = parse_output(output_serial.splitlines())
			else:
				threads, size, use_parallel_algorithm, exec_time = ("-", "-", "-", "-")

			output_pthreads = run_executable(executables[0], linear_system_size, num_of_threads, True)
			threads2, size2, use_parallel_algorithm2, exec_time2 = parse_output(output_pthreads.splitlines())

			results.append([linear_system_size, num_of_threads, exec_time, exec_time2])
	
	return results
			
				
def plot_table(data, filename, display_on_screen=False):
	plt.figure(figsize=(10, 6))
	plt.axis('off')
	plt.table(cellText=data, loc='center', cellLoc='center')
	fig = plt.figure(1)
	Path("./results").mkdir(parents=True, exist_ok=True)
	fig.savefig(filename, dpi=300)
	if display_on_screen:
		plt.show()
	print("Results have been saved to " + abspath(filename))





executables = ['./gauss_elimination']
linear_system_sizes = [3]
num_of_threads_list = [1, 2, 4, 8]

results = run_tests(executables, linear_system_sizes, num_of_threads_list)
plot_table(results, "./results/gauss_elimination.png")
