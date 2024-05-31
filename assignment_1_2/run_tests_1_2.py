import subprocess
import matplotlib.pyplot as plt
from pathlib import Path
from os.path import abspath


def run_executable(executable, m, n, p, num_of_threads):
	arguments = ['-m', str(m), '-n', str(n), '-p', str(p), '-t', str(num_of_threads)]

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

def run_tests(executables, matrix_sizes, num_of_threads_list):
	results = [['m', 'n', 'p', 'Threads', 'Execution Time']]
	for (m, n, p) in matrix_sizes:
		for num_of_threads in num_of_threads_list:
			output_pthreads = run_executable(executables[0], m, n, p, num_of_threads)
			threads, size_M, size_N, size_P, execution_time = parse_output(output_pthreads.splitlines())
			print(execution_time, "secs")

			results.append([m, n, p, num_of_threads, execution_time])
	
	return results
			
				
def plot_table(data, filename, display_on_screen=False):
	plt.figure(figsize=(10, 8))
	plt.axis('off')
	plt.table(cellText=data, loc='center', cellLoc='center')
	fig = plt.figure(1)
	Path("./results").mkdir(parents=True, exist_ok=True)
	fig.savefig(filename, dpi=300)
	if display_on_screen:
		plt.show()
	print("Results have been saved to " + abspath(filename))





executables = ['./matrix_mult_pthreads']
matrix_sizes = [(8000, 8000, 80), (8000, 8000, 1), (8000, 8000, 2), (8000, 8000, 4), (8000, 8000, 8),
				 (8, 8000000, 1), (8, 8000000, 2), (8, 8000000, 4), (8, 8000000, 8)]
num_of_threads_list = [1, 2, 4, 8]

matrix_sizes = [(1000, 1000, 2)]
num_of_threads_list = [1, 2, 4 , 8]

results = run_tests(executables, matrix_sizes, num_of_threads_list)
plot_table(results, "./results/matrix_mult_pthreads.png")
