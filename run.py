"""Start the Blood & Iron desktop game."""
import sys
import tkinter as tk
from tkinter import messagebox
from game import load_core
from interface import GameWindow

def main():
    root = tk.Tk()
    try:
        core = load_core()
    except Exception as exc:
        messagebox.showerror('Blood & Iron', f'Could not load the C simulation.\n{exc}\nSee README.md for setup.')
        root.destroy()
        return 1
    GameWindow(root, core)
    root.mainloop()
    return 0

if __name__ == '__main__':
    sys.exit(main())
