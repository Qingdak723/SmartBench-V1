clear
clc
close all

importedData = readtable("SmartBench_simulated.csv");

Time = importedData.time_s;
Voltage = importedData.voltage_V;
Current = importedData.current_A;
[Power, Resistance] = calculateElectrical(Voltage, Current);

mean_voltage = mean(Voltage);
mean_current = mean(Current);
mean_power = mean(Power);

max_voltage = max(Voltage);
min_voltage = min(Voltage);
max_current = max(Current);
min_current = min(Current);
max_power = max(Power);
min_power = min(Power);

range_voltage = range(Voltage);
range_current = range(Current);
range_power = range(Power);

std_voltage = std(Voltage);
std_current = std(Current);
std_power = std(Power);

fprintf('Mean voltage: %.4f V\n', mean_voltage);
fprintf('Mean current: %.4f A\n', mean_current);
fprintf('Mean power: %.4f W\n', mean_power);

fprintf('Max voltage: %.4f V\n', max_voltage);
fprintf('Max current: %.4f A\n', max_current);
fprintf('Max power: %.4f W\n', max_power);

fprintf('Min voltage: %.4f V\n', min_voltage);
fprintf('Min current: %.4f A\n', min_current);
fprintf('Min power: %.4f W\n', min_power);

fprintf('Range voltage: %.4f V\n', range_voltage);
fprintf('Range current: %.4f A\n', range_current);
fprintf('Range power: %.4f W\n', range_power);

fprintf('Standard Deviation of voltage: %.4f V\n', std_voltage);
fprintf('Standard Deviation of current: %.4f A\n', std_current);
fprintf('Standard Deviation of power: %.4f W\n', std_power);

fig1 = figure;
ax1 = subplot(2, 2, 1);
ax2 = subplot(2, 2, 2);
ax3 = subplot(2, 2, 3);
ax4 = subplot(2, 2, 4);

plot(ax1, Time, Voltage);
plot(ax2, Time, Current);
plot(ax3, Time, Power);
plot(ax4, Time, Resistance);
xlabel(ax1, 'Time(s)');
ylabel(ax1, 'Voltage (V)');
xlabel(ax2, 'Time(s)');
ylabel(ax2, 'Current (A)');
xlabel(ax3, 'Time(s)');
ylabel(ax3, 'Power (W)');
xlabel(ax4, 'Time(s)');
ylabel(ax4, 'Resistance (\Omega)');
title(ax1, "Voltage vs. Time");
title(ax2, "Current vs. Time");
title(ax3, "Power vs. Time");
title(ax4, "Resistance vs. Time");
grid(ax1,"on");
grid(ax2,"on");
grid(ax3,"on");
grid(ax4,"on");
sgtitle(fig1, 'SmartBench-V1 Analysis');

Analyzed_Table = table(Time, Voltage, Current, Power, Resistance);
writetable(Analyzed_Table, 'SmartBench_analyzed.csv');

Parameter = ["Voltage(V)"; "Current(A)"; "Power(W)"];
Mean = [mean_voltage; mean_current; mean_power];
Min = [min_voltage; min_current; min_power];
Max = [max_voltage; max_current; max_power];
Range = [range_voltage; range_current; range_power];
Std = [std_voltage; std_current; std_power];

Statistic_Table = table(Parameter, Mean, Min, Max, Range, Std);

writetable(Statistic_Table, 'SmartBench_statistics.csv');

%% Measurement Error Analysis
Reference_Voltage = 5;
Reference_Current = 0.1;
Reference_Power = Reference_Voltage * Reference_Current;

[Voltage_Error.Signed_Error, Voltage_Error.Absolute_Error, Voltage_Error.Percentage_Error, Voltage_Error.MAE, Voltage_Error.RMSE, Voltage_Error.Bias] = calculateError(Voltage, Reference_Voltage);
[Current_Error.Signed_Error, Current_Error.Absolute_Error, Current_Error.Percentage_Error, Current_Error.MAE, Current_Error.RMSE, Current_Error.Bias] = calculateError(Current, Reference_Current);
[Power_Error.Signed_Error, Power_Error.Absolute_Error, Power_Error.Percentage_Error, Power_Error.MAE, Power_Error.RMSE, Power_Error.Bias] = calculateError(Power, Reference_Power);

fprintf('MAE of Voltage: %.4f V.\n', Voltage_Error.MAE);
fprintf('MAE of Current: %.4f A.\n', Current_Error.MAE);
fprintf('MAE of Power: %.4f W.\n', Power_Error.MAE);

fprintf('RMSE of Voltage: %.4f V.\n', Voltage_Error.RMSE);
fprintf('RMSE of Current: %.4f A.\n', Current_Error.RMSE);
fprintf('RMSE of Power: %.4f W.\n', Power_Error.RMSE);

fprintf('Bias of Voltage: %.4f V.\n', Voltage_Error.Bias);
fprintf('Bias of Current: %.4f A.\n', Current_Error.Bias);
fprintf('Bias of Power: %.4f W.\n', Power_Error.Bias);

fig2 = figure;
ax5 = subplot(3, 1, 1);
ax6 = subplot(3, 1, 2);
ax7 = subplot(3, 1, 3);
plot(ax5, Time, Voltage_Error.Signed_Error);
plot(ax6, Time, Current_Error.Signed_Error);
plot(ax7, Time, Power_Error.Signed_Error);
yline(ax5, 0, '--r');
yline(ax6, 0, '--r');
yline(ax7, 0, '--r');
xlabel(ax5, 'Time(s)');
ylabel(ax5, 'Voltage Error (V)');
xlabel(ax6, 'Time(s)');
ylabel(ax6, 'Current Error (A)');
xlabel(ax7, 'Time(s)');
ylabel(ax7, 'Power Error (W)');
title(ax5, "Voltage Error vs. Time");
title(ax6, "Current Error vs. Time");
title(ax7, "Power Error vs. Time");
sgtitle(fig2, 'SmartBench Measurement Error Analysis');
grid(ax5,"on");
grid(ax6,"on");
grid(ax7,"on");

Reference = [Reference_Voltage; Reference_Current; Reference_Power];
MAE = [Voltage_Error.MAE; Current_Error.MAE; Power_Error.MAE];
RMSE = [Voltage_Error.RMSE; Current_Error.RMSE; Power_Error.RMSE];
Bias = [Voltage_Error.Bias; Current_Error.Bias; Power_Error.Bias];
Max_Percentage_Error = [max(Voltage_Error.Percentage_Error); max(Current_Error.Percentage_Error); max(Power_Error.Percentage_Error)];
Error_Table = table(Parameter, Reference, MAE, RMSE, Bias, Max_Percentage_Error);
writetable(Error_Table, 'SmartBench_error_summary.csv');