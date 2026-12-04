fs = 24000;              % Sample rate
t = 0:1/fs:0.3;          % Short duration (300 ms)

% --- Pitch sweep (frequency modulation) ---
f_start = 2000;          % Start frequency (Hz)
f_end = 200;             % End frequency (Hz)
f = linspace(f_start, f_end, length(t));

vibrato = 50 * sin(2*pi*30*t);   % 30 Hz modulation
f = f + vibrato;

% Generate waveform (sine with changing frequency)
phase = 2*pi*cumsum(f)/fs;
y = sin(phase);
% y = square(phase);

% --- Amplitude envelope (fast decay) ---
env = exp(-10*t);        % Exponential decay
y = y .* env;

subplot(2,1,1);
plot(env);
title("Amplitude envelope");
ylabel("Amplitude");
xlabel("Samples");

% --- Play sound ---
sound(y, fs);

% Optional: save to file
audiowrite('laser_sine.wav', y, fs);

subplot(2,1,2);
spectrogram(y,kaiser(256,5),220,512,fs,"yaxis")