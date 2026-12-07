clear;
clc;
close all;

% Design parameters
T_initial = 1000;
T_min = 100;
target_level = 16;

% Calculate decay coefficient
k = (T_min/T_initial)^(1/(target_level-1));

% Calculate flash duration
level = 1:30;
T = max(T_min, T_initial*k.^(level-1));

% Plot difficulty curve
plot(level,T,'LineWidth',2);
hold on;
yline(T_min,'--','Minimum Duration');
xline(target_level,':','Saturation Point');

xlabel('Level');
ylabel('Flash Duration (ms)');
title('Simon Says - Exponential Time Decay');

xlim([1 30]);
ylim([0 1100]);
grid on;

exportgraphics(gcf,'difficulty.png','Resolution',300);
