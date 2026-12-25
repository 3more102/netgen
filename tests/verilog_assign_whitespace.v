module top(VGND, VPWR, uo_out, plain);
  input VGND;
  input VPWR;
  output [5:0] uo_out;
  output plain;
  assign uo_out[ 0] = VGND;
  assign uo_out[1 ] = VPWR;
  assign uo_out[ 2 ] = VGND;
  assign uo_out[3] = VPWR;
  assign uo_out[ 5 : 4 ] = {VPWR, VGND};
  assign plain = VPWR;
endmodule
