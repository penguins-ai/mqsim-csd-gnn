# stats.py
import torch
import torch.serialization
from torch_geometric.data.data import DataEdgeAttr, DataTensorAttr
from torch_geometric.data.storage import GlobalStorage

# fix for PyTorch 2.6 + OGB compatibility
torch.serialization.add_safe_globals([DataEdgeAttr, DataTensorAttr, GlobalStorage])

import numpy as np
from ogb.nodeproppred import PygNodePropPredDataset

dataset = PygNodePropPredDataset(name='ogbn-arxiv', root='data/')
graph = dataset[0]

edge_index = graph.edge_index
num_nodes = graph.num_nodes

# Out-degree per node
degrees = torch.zeros(num_nodes, dtype=torch.long)
for src in edge_index[0]:
    degrees[src] += 1
degrees = degrees.numpy()

print("=== Dataset Statistics ===")
print(f"Total nodes:       {num_nodes:,}")
print(f"Total edges:       {graph.num_edges:,}")
print(f"Average degree:    {degrees.mean():.2f}")
print(f"Median degree:     {np.median(degrees):.1f}")
print(f"Min degree:        {degrees.min()}")
print(f"Max degree:        {degrees.max()}")
print(f"Std dev degree:    {degrees.std():.2f}")

BYTES_PER_NEIGHBOUR = 8
total_bytes = degrees.sum() * BYTES_PER_NEIGHBOUR
print(f"\nTotal storage for adjacency lists: {total_bytes / 1e6:.1f} MB")
print(f"  (at {BYTES_PER_NEIGHBOUR} bytes per neighbour ID)")

buckets = [0, 5, 10, 20, 50, 100, float('inf')]
labels  = ['0-4', '5-9', '10-19', '20-49', '50-99', '100+']
print("\nDegree distribution:")
for i in range(len(labels)):
    lo, hi = buckets[i], buckets[i+1]
    count = ((degrees >= lo) & (degrees < hi)).sum()
    pct = 100 * count / num_nodes
    print(f"  {labels[i]:>8} neighbours: {count:>7,} nodes ({pct:.1f}%)")