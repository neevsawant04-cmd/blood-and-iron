"""Tk interface for the native simulation."""
import ctypes
import queue
import secrets
import threading
import time
import tkinter as tk
from tkinter import messagebox, ttk
from game import new_state, save_game, load_game
from gpu_compute import available_gpus, bind_batch, simulate_batch

STYLES = ('Bajiquan', 'Fujian White Crane', 'Foshan Hung Ga', 'Wudang')
OPPONENTS = ('Roadside Challenger', 'Escort Guard', 'Rebel Scout', 'Veteran Duelist', 'Sect Gatekeeper')
BG, PANEL, INK, GOLD, RED = '#161b20', '#222b31', '#e9e3d5', '#e3b970', '#c36c56'

class GameWindow:
    def __init__(self, root, core):
        self.root, self.core = root, core
        self.state = None
        self.lab_token = None
        self.name, self.style = 'Wayfarer', STYLES[0]
        root.title('Blood & Iron')
        root.geometry('1000x680')
        root.minsize(760, 530)
        root.configure(bg=BG)
        theme = ttk.Style(root)
        theme.theme_use('clam')
        theme.configure('TFrame', background=BG)
        theme.configure('TLabel', background=BG, foreground=INK, font=('Segoe UI', 11))
        theme.configure('Title.TLabel', foreground=GOLD, font=('Segoe UI', 30, 'bold'))
        theme.configure('Heading.TLabel', foreground=GOLD, font=('Segoe UI', 16, 'bold'))
        theme.configure('TButton', background=PANEL, foreground=INK, padding=9, font=('Segoe UI', 11))
        theme.map('TButton', background=[('active', '#36444d')])
        theme.configure('TProgressbar', background=GOLD, troughcolor=PANEL)
        root.bind('<Escape>', lambda event: self.menu())
        root.protocol('WM_DELETE_WINDOW', self.close)
        self.menu()

    def clear(self):
        self.lab_token = None
        for child in self.root.winfo_children():
            child.destroy()
        self.root.unbind('<KeyPress>')

    def menu(self):
        if self.state is not None:
            self.persist()
        self.clear()
        panel = ttk.Frame(self.root, padding=48)
        panel.pack(fill='both', expand=True)
        ttk.Label(panel, text='BLOOD & IRON', style='Title.TLabel').pack(anchor='w', pady=(45, 10))
        ttk.Label(panel, text='A martial simulation journey').pack(anchor='w', pady=(0, 35))
        ttk.Button(panel, text='Continue journey', command=self.resume).pack(anchor='w', fill='x', pady=5)
        ttk.Button(panel, text='New character', command=self.creator).pack(anchor='w', fill='x', pady=5)
        ttk.Button(panel, text='Simulation lab (GPU / CPU)', command=self.lab).pack(anchor='w', fill='x', pady=5)
        ttk.Button(panel, text='Quit', command=self.close).pack(anchor='w', fill='x', pady=5)

    def lab(self):
        self.clear()
        token = self.lab_token = object()
        devices = available_gpus()
        bind_batch(self.core)
        panel = ttk.Frame(self.root, padding=40)
        panel.pack(fill='both', expand=True)
        ttk.Label(panel, text='Simulation lab', style='Title.TLabel').pack(anchor='w', pady=(10, 16))
        ttk.Label(panel, text='Run independent sparring rounds in parallel on an OpenCL GPU or the CPU.',
                  wraplength=680).pack(anchor='w', pady=(0, 20))
        choices = ['Automatic (GPU when available)', 'CPU'] + [
            f'GPU {i + 1}: {name}' for i, name in enumerate(devices)]
        selected = tk.StringVar(value=choices[0])
        ttk.Label(panel, text='Compute device').pack(anchor='w')
        ttk.Combobox(panel, values=choices, textvariable=selected, state='readonly',
                     width=52).pack(anchor='w', pady=(4, 12))
        if not devices:
            ttk.Label(panel, text='No OpenCL GPU detected. Automatic mode will use the CPU.',
                      wraplength=680).pack(anchor='w', pady=(0, 10))
        ttk.Label(panel, text='Number of rounds (1 to 1,000,000)').pack(anchor='w')
        count = tk.StringVar(value='65536')
        ttk.Entry(panel, textvariable=count, width=20).pack(anchor='w', pady=(4, 12))
        status = tk.StringVar(value='Ready.')
        ttk.Label(panel, textvariable=status, wraplength=680).pack(anchor='w', pady=12)
        messages = queue.Queue()

        def poll():
            if self.lab_token is not token:
                return
            try:
                result = messages.get_nowait()
            except queue.Empty:
                self.root.after(100, poll)
                return
            status.set(result)
            start.configure(state='normal')

        def launch():
            try:
                amount = int(count.get())
                if not 1 <= amount <= 1_000_000:
                    raise ValueError
            except ValueError:
                status.set('Enter a whole number between 1 and 1,000,000.')
                return
            choice = choices.index(selected.get())
            backend = 'auto' if choice == 0 else 'cpu' if choice == 1 else str(choice - 2)
            round_number = self.state.round_number if self.state is not None else 1
            seed = secrets.randbits(32)
            start.configure(state='disabled')
            status.set('Running simulations. The first GPU run may include kernel compilation.')

            def work():
                try:
                    began = time.perf_counter()
                    results, device = simulate_batch(self.core, seed, round_number, amount, backend)
                    wins = sum(value > 0 for value in results)
                    turns = sum(abs(value) for value in results)
                    elapsed = time.perf_counter() - began
                    messages.put(f'{device} | {amount:,} rounds | {wins:,} wins '
                                 f'({wins / amount:.1%}) | {turns / amount:.1f} average turns | {elapsed:.2f}s')
                except Exception as exc:
                    messages.put(f'Simulation failed: {exc}')
            threading.Thread(target=work, daemon=True).start()
            self.root.after(100, poll)

        start = ttk.Button(panel, text='Run batch', command=launch)
        start.pack(anchor='w', pady=4)
        ttk.Button(panel, text='Back', command=self.menu).pack(anchor='w', pady=4)

    def creator(self):
        self.clear()
        panel = ttk.Frame(self.root, padding=48)
        panel.pack(fill='both', expand=True)
        ttk.Label(panel, text='Create a fighter', style='Title.TLabel').pack(anchor='w', pady=(20, 20))
        ttk.Label(panel, text='Fighter name').pack(anchor='w')
        name = tk.StringVar(value=self.name)
        ttk.Entry(panel, textvariable=name, width=35).pack(anchor='w', pady=(4, 16))
        ttk.Label(panel, text='Starting style').pack(anchor='w')
        style = tk.StringVar(value=self.style)
        ttk.Combobox(panel, textvariable=style, values=STYLES, state='readonly', width=32).pack(anchor='w', pady=(4, 20))
        def begin():
            if self.state is not None or self.has_save():
                if not messagebox.askyesno('New journey', 'Replace the current saved journey?'):
                    return
            self.name = name.get().strip()[:40] or 'Wayfarer'
            self.style = style.get()
            self.state = new_state(self.core)
            self.persist()
            self.arena('Your journey begins.')
        ttk.Button(panel, text='Enter the courtyard', command=begin).pack(anchor='w')
        ttk.Button(panel, text='Back', command=self.menu).pack(anchor='w', pady=8)

    @staticmethod
    def has_save():
        from game import SAVE
        return SAVE.exists() or SAVE.with_suffix('.bak').exists()

    def resume(self):
        try:
            self.state, self.name, self.style = load_game()
        except ValueError as exc:
            messagebox.showinfo('Continue journey', str(exc))
            return
        self.arena('Journey restored.')

    def persist(self):
        if self.state is not None:
            try:
                save_game(self.state, self.name, self.style)
            except (OSError, ValueError) as exc:
                messagebox.showerror('Save failed', str(exc))

    def close(self):
        self.persist()
        self.root.destroy()

    def arena(self, message):
        self.clear()
        s = self.state
        outer = ttk.Frame(self.root, padding=20)
        outer.pack(fill='both', expand=True)
        ttk.Label(outer, text='COURTYARD CRUCIBLE', style='Heading.TLabel').pack(anchor='w')
        opponent = OPPONENTS[min(s.round_number - 1, len(OPPONENTS) - 1)]
        ttk.Label(outer, text=f'{self.name}  |  {self.style}  |  Round {s.round_number}  |  XP {s.experience}').pack(anchor='w', pady=(2, 10))
        canvas = tk.Canvas(outer, bg=PANEL, height=205, highlightthickness=0)
        canvas.pack(fill='both', expand=True)
        def draw(event=None):
            w, h = canvas.winfo_width(), canvas.winfo_height()
            canvas.delete('all')
            canvas.create_rectangle(0, 0, w, h*.58, fill='#34443f', outline='')
            canvas.create_rectangle(0, h*.58, w, h, fill='#605343', outline='')
            for x in range(0, w+1, 90):
                canvas.create_line(x, 0, x, h*.58, fill='#49564c', width=3)
            for x, color, label in ((w*.28, GOLD, self.name), (w*.72, RED, opponent)):
                y=h*.60
                canvas.create_oval(x-17,y-62,x+17,y-28,fill=color,outline='')
                canvas.create_polygon(x-24,y-24,x+24,y-24,x+16,y+30,x-16,y+30,fill=color,outline='')
                canvas.create_line(x-10,y+25,x-17,y+59,fill=color,width=10)
                canvas.create_line(x+10,y+25,x+17,y+59,fill=color,width=10)
                canvas.create_text(x, h-8, text=label, anchor='s', fill=INK, font=('Segoe UI',10,'bold'))
        canvas.bind('<Configure>', draw)
        for label, value in (('Arm guard', s.player_arm), ('Core breath', s.player_core), ('Leg root', s.player_leg),
                             ('Opponent arm', s.opponent_arm), ('Opponent core', s.opponent_core), ('Opponent leg', s.opponent_leg)):
            row = ttk.Frame(outer)
            row.pack(fill='x', pady=1)
            ttk.Label(row, text=label, width=16).pack(side='left')
            ttk.Progressbar(row, maximum=100, value=value).pack(side='left', fill='x', expand=True, padx=8)
            ttk.Label(row, text=str(value), width=4).pack(side='right')
        ttk.Label(outer, text=message, wraplength=700).pack(anchor='w', pady=8)
        actions = ttk.Frame(outer)
        actions.pack(fill='x')
        if s.status == 0:
            for i, label in enumerate(('Strike', 'Guard', 'Focus', 'Retreat')):
                ttk.Button(actions, text=label, command=lambda a=i: self.act(a)).pack(side='left', padx=3)
            self.root.bind('<KeyPress>', self.keypress)
        else:
            ttk.Button(actions, text='Continue', command=self.next_round).pack(side='left', padx=3)
        ttk.Button(actions, text='Save and menu', command=self.menu).pack(side='right')

    def keypress(self, event):
        keys = {'1': 0, '2': 1, '3': 2, '4': 3}
        if event.char in keys:
            self.act(keys[event.char])

    def act(self, action):
        result = self.core.bai_step(ctypes.byref(self.state), action)
        if result == -2:
            message = 'Your stamina is too low to strike. Use Guard or Focus.'
        elif self.state.status:
            message = {1:'Victory. You earned 25 experience.', 2:'Defeat. Continue to retry the round.', 3:'You withdrew from the crucible.'}[self.state.status]
        else:
            message = ('Strike resolved.', 'Guard restored some stamina.', 'Focus resolved.', 'You withdrew.')[action]
        self.persist()
        self.arena(message)

    def next_round(self):
        self.core.bai_next_round(ctypes.byref(self.state))
        self.persist()
        self.arena('The next crucible begins.')
