# generate_graph.py
import torch
import torch.serialization
from torch_geometric.data.data import DataEdgeAttr, DataTensorAttr
from torch_geometric.data.storage import GlobalStorage

# fix for PyTorch 2.6 + OGB compatibility
torch.serialization.add_safe_globals([DataEdgeAttr, DataTensorAttr, GlobalStorage])

from ogb.nodeproppred import PygNodePropPredDataset

dataset = PygNodePropPredDataset(name='ogbn-arxiv', root='data/')
graph = dataset[0]

edge_index = graph.edge_index
num_nodes = graph.num_nodes

# Build adjacency list
adj = [[] for _ in range(num_nodes)]
for i in range(edge_index.shape[1]):
    src = edge_index[0, i].item()
    dst = edge_index[1, i].item()
    adj[src].append(dst)

SECTORS_PER_NEIGHBOUR = 1
LBA_START = 1000

lba = LBA_START
with open('graph.txt', 'w') as f:
    for node_id in range(num_nodes):
        neighbour_count = len(adj[node_id])
        f.write(f"{node_id} {lba} {neighbour_count}\n")
        lba += max(neighbour_count, 1)

print(f"graph.txt written. Final LBA: {lba}")