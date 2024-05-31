import matplotlib.pyplot as plt
from pathlib import Path
from os.path import abspath

def plot_table(data, filename, figsize, display_on_screen=False):
	plt.figure(figsize=figsize)
	plt.axis('off')
	plt.table(cellText=data, loc='center', cellLoc='center')
	fig = plt.figure(1)
	Path("./results").mkdir(parents=True, exist_ok=True)
	fig.savefig(filename, dpi=300)
	if display_on_screen:
		plt.show()
	print("Results have been saved to " + abspath(filename))