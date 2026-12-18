"""Tk interface for the native simulation."""
import ctypes
import tkinter as tk
from tkinter import messagebox, ttk
from game import new_state, save_game, load_game

STYLES = ('Bajiquan', 'Fujian White Crane', 'Foshan Hung Ga', 'Wudang')
OPPONENTS = ('Roadside Challenger', 'Escort Guard', 'Rebel Scout', 'Veteran Duelist', 'Sect Gatekeeper')
BG, PANEL, INK, GOLD, RED = '#161b20', '#222b31', '#e9e3d5', '#e3b970', '#c36c56'

class GameWindow:
    def __init__(self, root, core):
        self.root, self.core = root, core
        self.state = None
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
        ttk.Button(panel, text='Quit', command=self.close).pack(anchor='w', fill='x', pady=5)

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
