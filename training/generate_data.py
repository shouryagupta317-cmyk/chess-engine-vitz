import os
import random
import chess
import chess.engine

engine = chess.engine.SimpleEngine.popen_uci(r"C:\Users\ASUS\Downloads\stockfish-windows-x86-64-universal\stockfish\stockfish-windows-x86-64-universal.exe")
target = 100000
added = 0
st = set()
try:
    with open("training/data/positions.txt", "w", encoding = "utf-8") as file:
        while added < target:
            board = chess.Board()
            x = random.randint(4, 14)
            for _ in range(x):
                if board.is_game_over():
                    break
                legal_moves = list(board.legal_moves)
                move = random.choice(legal_moves)
                board.push(move)
            MAX_PLIES = 50
            for _ in range(MAX_PLIES):
                if board.is_game_over():
                    break
                info = engine.analyse(board, chess.engine.Limit(nodes = 2000))
                pv = info.get("pv")
                if board.is_check() or (pv and (board.is_capture(pv[0]) or pv[0].promotion is not None)):
                    pass
                else:
                    fen = board.fen()
                    if fen not in st:
                        st.add(fen)
                        cp = info["score"].relative.score(mate_score = 100000)
                        file.write(f"{fen}|{cp}\n")
                        added += 1
                        if added % 1000 == 0:
                            print(f"{100 * added / target}% done")
                        if added >= target:
                            break
                if random.random() < 0.20 or not pv:
                    legal_moves = list(board.legal_moves)
                    move = random.choice(legal_moves)
                    board.push(move)
                else:
                    board.push(pv[0])
finally:
    engine.quit()
