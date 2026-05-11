# plot_lab3.py
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from itertools import product

# Читаем данные (без заголовка)
col_names = ['mu', 'lambda', 'm', 'n', 'theta', 'T']
df = pd.read_csv('l5_newest_all', sep=';', names=col_names)

# Переопределяем lambda как float для удобства
df['lambda'] = df['lambda'].astype(float)
df['mu'] = df['mu'].astype(int)
df['m'] = df['m'].astype(int)

# Значения параметров
mus = sorted(df['mu'].unique())
lambs = sorted(df['lambda'].unique())
ms = sorted(df['m'].unique())
ns = sorted(df['n'].unique())

# Стили для графиков
colors = ['blue', 'red', 'green']
markers = ['o', 's', 'D']

# 1. Графики θ(n) для различных λ (при фиксированных μ и m)
# Создадим отдельные графики для каждой пары (μ, m)
for mu, m_val in product(mus, ms):
    fig, ax = plt.subplots(figsize=(8, 6))
    subset = df[(df['mu'] == mu) & (df['m'] == m_val)]
    for lam, c, mk in zip(lambs, colors, markers):
        data = subset[subset['lambda'] == lam].sort_values('n')
        ax.plot(data['n'], data['theta'], 'o-', color=c, marker=mk,
                label=f'λ={lam:.0e}')
    ax.set_xlabel('n')
    ax.set_ylabel('θ (среднее время безотказной работы)')
    ax.set_yscale('log')
    ax.set_title(f'Зависимость θ от n при μ={mu}, m={m_val}')
    ax.legend()
    ax.grid(True, which='both', ls='--')
    plt.tight_layout()
    plt.savefig(f'theta_vs_n_mu{mu}_m{m_val}.png')
    plt.close()

# 2. Графики T(n) аналогично
for mu, m_val in product(mus, ms):
    fig, ax = plt.subplots(figsize=(8, 6))
    subset = df[(df['mu'] == mu) & (df['m'] == m_val)]
    for lam, c, mk in zip(lambs, colors, markers):
        data = subset[subset['lambda'] == lam].sort_values('n')
        ax.plot(data['n'], data['T'], 'o-', color=c, marker=mk,
                label=f'λ={lam:.0e}')
    ax.set_xlabel('n')
    ax.set_ylabel('T (среднее время восстановления)')
    ax.set_title(f'Зависимость T от n при μ={mu}, m={m_val}')
    ax.legend()
    ax.grid(True, ls='--')
    plt.tight_layout()
    plt.savefig(f'T_vs_n_mu{mu}_m{m_val}.png')
    plt.close()

# 3. Зависимость θ от λ (при фиксированных n, μ, m)
# Выберем, например, крайние n: 65527 и 65536, и все μ, m
for mu in mus:
    for m_val in ms:
        fig, ax = plt.subplots(figsize=(8, 6))
        for n_sel, mk in zip([65527, 65536], ['o', 's']):
            subset = df[(df['mu'] == mu) & (df['m'] == m_val) & (df['n'] == n_sel)]
            subset = subset.sort_values('lambda')
            ax.plot(subset['lambda'], subset['theta'], marker=mk, label=f'n={n_sel}')
        ax.set_xlabel('λ')
        ax.set_ylabel('θ')
        ax.set_xscale('log')
        ax.set_yscale('log')
        ax.set_title(f'Зависимость θ от λ (μ={mu}, m={m_val})')
        ax.legend()
        ax.grid(True, which='both', ls='--')
        plt.tight_layout()
        plt.savefig(f'theta_vs_lambda_mu{mu}_m{m_val}.png')
        plt.close()

# 4. Зависимость θ от μ (при фиксированных n, λ, m)
# Возьмём n=65527 и n=65536 для каждой комбинации (λ, m)
for lam in lambs:
    for m_val in ms:
        fig, ax = plt.subplots(figsize=(8, 6))
        for n_sel, mk in zip([65527, 65536], ['o', 's']):
            subset = df[(df['lambda'] == lam) & (df['m'] == m_val) & (df['n'] == n_sel)]
            subset = subset.sort_values('mu')
            ax.plot(subset['mu'], subset['theta'], marker=mk, label=f'n={n_sel}')
        ax.set_xlabel('μ')
        ax.set_ylabel('θ')
        ax.set_xscale('log')
        ax.set_yscale('log')
        ax.set_title(f'Зависимость θ от μ (λ={lam:.0e}, m={m_val})')
        ax.legend()
        ax.grid(True, which='both', ls='--')
        plt.tight_layout()
        plt.savefig(f'theta_vs_mu_lambda{lam:.0e}_m{m_val}.png')
        plt.close()

# 5. Зависимость θ от m (при фиксированных n, λ, μ)
for mu in mus:
    for lam in lambs:
        fig, ax = plt.subplots(figsize=(8, 6))
        for n_sel, mk in zip([65527, 65536], ['o', 's']):
            subset = df[(df['mu'] == mu) & (df['lambda'] == lam) & (df['n'] == n_sel)]
            subset = subset.sort_values('m')
            ax.plot(subset['m'], subset['theta'], marker=mk, label=f'n={n_sel}')
        ax.set_xlabel('m (число ремонтных устройств)')
        ax.set_ylabel('θ')
        ax.set_yscale('log')
        ax.set_title(f'Зависимость θ от m (μ={mu}, λ={lam:.0e})')
        ax.legend()
        ax.grid(True, which='both', ls='--')
        plt.tight_layout()
        plt.savefig(f'theta_vs_m_mu{mu}_lambda{lam:.0e}.png')
        plt.close()

# Аналогично можно построить графики для T в зависимости от λ, μ, m,
# подставив везде 'T' вместо 'theta' и убрав log-шкалу (T меняется слабо).
# Ниже пример для T от λ (для краткости).
for mu in mus:
    for m_val in ms:
        fig, ax = plt.subplots(figsize=(8, 6))
        for n_sel, mk in zip([65527, 65536], ['o', 's']):
            subset = df[(df['mu'] == mu) & (df['m'] == m_val) & (df['n'] == n_sel)]
            subset = subset.sort_values('lambda')
            ax.plot(subset['lambda'], subset['T'], marker=mk, label=f'n={n_sel}')
        ax.set_xlabel('λ')
        ax.set_ylabel('T')
        ax.set_xscale('log')
        ax.set_title(f'Зависимость T от λ (μ={mu}, m={m_val})')
        ax.legend()
        ax.grid(True, ls='--')
        plt.tight_layout()
        plt.savefig(f'T_vs_lambda_mu{mu}_m{m_val}.png')
        plt.close()

print("Готово! Графики сохранены в текущей папке.")