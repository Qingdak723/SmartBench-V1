
function [Signed_Error, Absolute_Error, Percentage_Error, MAE, RMSE, Bias] = calculateError(Measured, Reference)

    Signed_Error = Measured - Reference;

    Absolute_Error = abs(Signed_Error);

    Percentage_Error = Absolute_Error ./ abs(Reference) .* 100;

    MAE = mean(Absolute_Error);
    
    RMSE = sqrt(mean((Signed_Error) .^ 2));

    Bias = mean(Signed_Error);

end