import subprocess
import matplotlib.pyplot as plt
from pathlib import Path


def run_executable(executable, m, n, num_of_threads):
	arguments = ['-m', str(m), '-n', str(n), '-p', str(num_of_threads)]

	print(executable, ' '.join(arguments))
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


	return num_of_threads, rows_M, rows_N, execution_time

def run_tests(executables, matrix_sizes, num_of_threads_list):
	results = [['m', 'n', 'Threads', 'Execution Time']]
	for (m, n) in matrix_sizes:
		for num_of_threads in num_of_threads_list:
			output_pthreads = run_executable(executables[0], m, n, num_of_threads)
			num_of_threads, rows_M, rows_N, execution_time = parse_output(output_pthreads.splitlines())

			results.append([rows_M, rows_N, num_of_threads, execution_time])
	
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





executables = ['./matrix_vec_mult_omp']
matrix_sizes = [(8000, 8000), (8, 8000000)]
num_of_threads_list = [80, 1, 2, 4, 8]

matrix_sizes = [(8000, 8000), (16000, 16000)]
num_of_threads_list = [1, 2, 4, 8, 80]

results = run_tests(executables, matrix_sizes, num_of_threads_list)
print(results)
plot_table(results, "./results/matrix_vec_mult_omp.png")
