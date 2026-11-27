module countQ1 ( clk , Ld8 , Enable , S5 , Q ) ;
input clk , Ld8 , Enable ;
output reg S5 ;
output reg [3:0] Q ;

always @(posedge clk) begin

if(Ld8) 
    Q <= 4'b1000;

else if(Enable) 
    if (Q == 4'b0011)
        Q <= 4'b1000;
    else
        Q <= Q-4'b0001;
    
end

always@(*) begin
    if(Q == 4'b0101)
        S5 = 1'b1;
    else
        S5 = 1'b0;

end 


endmodule