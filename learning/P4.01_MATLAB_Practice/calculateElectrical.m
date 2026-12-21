function [power, resistance] = calculateElectrical(voltage, current)

power = voltage .* current;
resistance = voltage ./ current;

end