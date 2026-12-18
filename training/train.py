import os
import random
import chess
import chess.engine
import math
import numpy as np
import torch
from torch.utils.data import DataLoader, TensorDataset
import torch.nn as nn

def board_to_features(fen: str) -> np.ndarray:
    board = chess.Board(fen)
    x = np.zeros(768, dtype = np.float32)
    for sq, piece in board.piece_map().items():
        plane = (0 if piece.color == board.turn else 6) + (piece.piece_type - 1)
        map_sq = sq if board.turn == chess.WHITE else chess.square_mirror(sq)
        x[plane * 64 + map_sq] = 1.0
    return x

st = set()
feature_list = []
cps = []

with open("data/positions.txt", "r", encoding="utf-8") as file:
    for line in file:
        line = line.strip()
        if not line:
            continue
        fen, cp_str = line.split("|")
        if fen in st:
            continue
        st.add(fen)
        feature_list.append(board_to_features(fen))
        cps.append(float(cp_str))

X_np = np.array(feature_list, dtype = np.float32)
cp_arr = np.array(cps, dtype = np.float64)
cp_arr = np.clip(cp_arr, -4000.0, 4000.0)
y_np = (1.0 / (1.0 + np.exp(-cp_arr / 400.0))).astype(np.float32).reshape(-1, 1)


rng = np.random.default_rng(67)
perm = rng.permutation(len(feature_list))
X_np = X_np[perm]
y_np = y_np[perm]
split = int(0.9 * len(feature_list))

X_train = torch.from_numpy(X_np[:split])
X_val   = torch.from_numpy(X_np[split:])
y_train = torch.from_numpy(y_np[:split])
y_val   = torch.from_numpy(y_np[split:])

loader = DataLoader(TensorDataset(X_train, y_train), batch_size = 256, shuffle = True)

class ChessNN(nn.Module):
    def __init__(self):
        super().__init__()
        self.fc1 = nn.Linear(768, 128)
        self.fc2 = nn.Linear(128, 32)
        self.fc3 = nn.Linear(32, 1)

    def forward(self, x):
        h1 = torch.clamp(self.fc1(x), 0.0, 1.0)
        h2 = torch.clamp(self.fc2(h1), 0.0, 1.0)
        return self.fc3(h2)

model = ChessNN()
optimizer = torch.optim.Adam(model.parameters(), lr = 0.001)
loss_fn = nn.BCEWithLogitsLoss()

for epoch in range(25):
    for bx, by in loader:
        optimizer.zero_grad()
        y_pred = model(bx)
        loss = loss_fn(y_pred, by)
        loss.backward()
        optimizer.step()
    with torch.no_grad():
        loss = loss_fn(model(X_val), y_val)
        print(f"loss : {loss}\n")
    
with open("weights.bin", "wb") as file :
    for arr in [
        model.fc1.weight.detach().cpu().numpy().T,
        model.fc1.bias.detach().cpu().numpy(),
        model.fc2.weight.detach().cpu().numpy().T,
        model.fc2.bias.detach().cpu().numpy(),
        model.fc3.weight.detach().cpu().numpy().T,
        model.fc3.bias.detach().cpu().numpy(),
    ]:
        np.ascontiguousarray(arr, dtype=np.float32).tofile(file)
