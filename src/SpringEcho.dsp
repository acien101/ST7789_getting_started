import("stdfaust.lib");

maxDelay_s = 5;

// UI controls
feedbackGain = hslider("FeedbackGain", 0.5, 0, 1, 0.01);
delay_s = hslider("Delay_s", 0.5, 0.01, maxDelay_s, 0.01);
pitchShift = hslider("PitchShift", 0, -12, 12, 0.01);
wetAmount  = hslider("WetAmount [unit:%]", 0.5, 0, 1, 0.01) : si.smoo;

// Feedback line
fline = vgroup("Feedback line",
    de.delay(ba.sec2samp(maxDelay_s), ba.sec2samp(delay_s)) 
    * feedbackGain
);

// Gate controls what enters the delay loop
FX = _ : +~fline : ef.transpose( 1000, 10, pitchShift);

process = si.bus(inputs(FX)) : ef.dryWetMixer(wetAmount, FX) : si.bus(inputs(FX));