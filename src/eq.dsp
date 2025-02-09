import("stdfaust.lib");

M = 1;
N = 4;
ftop = 10000;

fader(i) = vslider("Band%2i [unit:dB] [style:knob]", -10, -70, 10, 0.1) : si.smoo;

// Function to apply the filter bank and gains
eq_channel(input) = input : fi.mth_octave_filterbank_default(M, ftop, N) 
                         : sum(i, N, (*(ba.db2linear(fader(N-i)))));

// Apply equalization to left and right channels separately
process = _,_ : (eq_channel, eq_channel);