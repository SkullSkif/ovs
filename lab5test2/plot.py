# plot_lab3_6graphs.py
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Читаем данные (без заголовка) — порядок колонок: mu, lambda, m, n, theta, T
col_names = ['mu', 'lambda', 'm', 'n', 'theta', 'T']
df = pd.read_csv('lab5.out', sep=';', names=col_names)

# Приведение типов
df['lambda'] = df['lambda'].astype(float)
df['mu'] = df['mu'].astype(int)
df['m'] = df['m'].astype(int)
df['n'] = df['n'].astype(int)

# ------------------- Фиксированные параметры для каждого графика -------------------
# Для графиков, где варьируется mu: фиксируем lambda = 1e-6, m = 2
FIX_LAM_FOR_MU = 1e-6
FIX_M_FOR_MU = 2

# Для графиков, где варьируется lambda: фиксируем mu = 10, m = 2
FIX_MU_FOR_LAM = 10
FIX_M_FOR_LAM = 2

# Для графиков, где варьируется m: фиксируем lambda = 1e-6, mu = 10
FIX_LAM_FOR_M = 1e-6
FIX_MU_FOR_M = 10

# Значения параметров для линий
mus = [1, 10, 100, 1000]
lambs = [1e-6, 1e-7, 1e-5]
ms = [1, 2, 3]

# Настройка стилей
colors_mu = ['blue', 'red', 'green', 'orange']
markers_mu = ['o', 's', 'D', '^']
colors_3 = ['blue', 'red', 'green']
markers_3 = ['o', 's', 'D']

# =====================================================================
# 1) Зависимость Θ(n) для различных µ
# =====================================================================
plt.figure(figsize=(8, 6))
subset = df[(df['lambda'] == FIX_LAM_FOR_MU) & (df['m'] == FIX_M_FOR_MU)]
for mu, c, mk in zip(mus, colors_mu, markers_mu):
    data = subset[subset['mu'] == mu].sort_values('n')
    plt.plot(data['n'], data['theta'], marker=mk, color=c, linestyle='-',
             label=f'µ = {mu}')
plt.xlabel('n')
plt.ylabel('θ (среднее время безотказной работы)')
plt.yscale('log')
plt.title(f'Зависимость θ от n при λ = {FIX_LAM_FOR_MU:.0e}, m = {FIX_M_FOR_MU}')
plt.legend()
plt.grid(True, which='both', ls='--')
plt.tight_layout()
plt.savefig('theta_vs_n_by_mu.png')
plt.close()

# =====================================================================
# 2) Зависимость Θ(n) для различных λ
# =====================================================================
plt.figure(figsize=(8, 6))
subset = df[(df['mu'] == FIX_MU_FOR_LAM) & (df['m'] == FIX_M_FOR_LAM)]
for lam, c, mk in zip(lambs, colors_3, markers_3):
    data = subset[subset['lambda'] == lam].sort_values('n')
    plt.plot(data['n'], data['theta'], marker=mk, color=c, linestyle='-',
             label=f'λ = {lam:.0e}')
plt.xlabel('n')
plt.ylabel('θ (среднее время безотказной работы)')
plt.yscale('log')
plt.title(f'Зависимость θ от n при µ = {FIX_MU_FOR_LAM}, m = {FIX_M_FOR_LAM}')
plt.legend()
plt.grid(True, which='both', ls='--')
plt.tight_layout()
plt.savefig('theta_vs_n_by_lambda.png')
plt.close()

# =====================================================================
# 3) Зависимость Θ(n) для различных m
# =====================================================================
plt.figure(figsize=(8, 6))
subset = df[(df['lambda'] == FIX_LAM_FOR_M) & (df['mu'] == FIX_MU_FOR_M)]
for m_val, c, mk in zip(ms, colors_3, markers_3):
    data = subset[subset['m'] == m_val].sort_values('n')
    plt.plot(data['n'], data['theta'], marker=mk, color=c, linestyle='-',
             label=f'm = {m_val}')
plt.xlabel('n')
plt.ylabel('θ (среднее время безотказной работы)')
plt.yscale('log')
plt.title(f'Зависимость θ от n при λ = {FIX_LAM_FOR_M:.0e}, µ = {FIX_MU_FOR_M}')
plt.legend()
plt.grid(True, which='both', ls='--')
plt.tight_layout()
plt.savefig('theta_vs_n_by_m.png')
plt.close()

# =====================================================================
# 4) Зависимость T(n) для различных µ
# =====================================================================
plt.figure(figsize=(8, 6))
subset = df[(df['lambda'] == FIX_LAM_FOR_MU) & (df['m'] == FIX_M_FOR_MU)]
for mu, c, mk in zip(mus, colors_mu, markers_mu):
    data = subset[subset['mu'] == mu].sort_values('n')
    plt.plot(data['n'], data['T'], marker=mk, color=c, linestyle='-',
             label=f'µ = {mu}')
plt.xlabel('n')
plt.ylabel('T (среднее время восстановления)')
plt.title(f'Зависимость T от n при λ = {FIX_LAM_FOR_MU:.0e}, m = {FIX_M_FOR_MU}')
plt.legend()
plt.grid(True, ls='--')
plt.tight_layout()
plt.savefig('T_vs_n_by_mu.png')
plt.close()

# =====================================================================
# 5) Зависимость T(n) для различных λ
# =====================================================================
plt.figure(figsize=(8, 6))
subset = df[(df['mu'] == FIX_MU_FOR_LAM) & (df['m'] == FIX_M_FOR_LAM)]
for lam, c, mk in zip(lambs, colors_3, markers_3):
    data = subset[subset['lambda'] == lam].sort_values('n')
    plt.plot(data['n'], data['T'], marker=mk, color=c, linestyle='-',
             label=f'λ = {lam:.0e}')
plt.xlabel('n')
plt.ylabel('T (среднее время восстановления)')
plt.title(f'Зависимость T от n при µ = {FIX_MU_FOR_LAM}, m = {FIX_M_FOR_LAM}')
plt.legend()
plt.grid(True, ls='--')
plt.tight_layout()
plt.savefig('T_vs_n_by_lambda.png')
plt.close()

# =====================================================================
# 6) Зависимость T(n) для различных m
# =====================================================================
plt.figure(figsize=(8, 6))
subset = df[(df['lambda'] == FIX_LAM_FOR_M) & (df['mu'] == FIX_MU_FOR_M)]
for m_val, c, mk in zip(ms, colors_3, markers_3):
    data = subset[subset['m'] == m_val].sort_values('n')
    plt.plot(data['n'], data['T'], marker=mk, color=c, linestyle='-',
             label=f'm = {m_val}')
plt.xlabel('n')
plt.ylabel('T (среднее время восстановления)')
plt.title(f'Зависимость T от n при λ = {FIX_LAM_FOR_M:.0e}, µ = {FIX_MU_FOR_M}')
plt.legend()
plt.grid(True, ls='--')
plt.tight_layout()
plt.savefig('T_vs_n_by_m.png')
plt.close()

print("Готово! Создано 6 графиков:")
print("theta_vs_n_by_mu.png")
print("theta_vs_n_by_lambda.png")
print("theta_vs_n_by_m.png")
print("T_vs_n_by_mu.png")
print("T_vs_n_by_lambda.png")
print("T_vs_n_by_m.png")