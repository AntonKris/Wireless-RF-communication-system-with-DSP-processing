fs = 24000;
sample_count = 9600;
y = 2 * rand(1,sample_count) - 1;

subplot(4,1,1);
plot(y);
title("Noise");

[b_coef,a_coef] = sos2tf(SOS,G);

y = filter(b_coef,a_coef,y);

subplot(4,1,2);
plot(y);
title("Filtered noise");

A = linspace(0,1,int32(0.05*sample_count));
D = linspace(1,0.3,int32(0.05*sample_count));
R = linspace(0.3,0,int32(0.9*sample_count));
ADSR = [A D R];

subplot(4,1,3);
plot(ADSR);
title("ADSR envelope");
ylabel("Amplitude");
xlabel("Samples");

y = y .* ADSR;

subplot(4,1,4);
plot(y);
title("Result");

sound(y,fs);