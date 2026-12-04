function laserSoundUI()

    % Create UI
    fig = uifigure('Name', 'Laser Sound Generator', 'Position', [100 100 420 450]);

    % --- Sliders ---

    % Start Frequency
    uilabel(fig, 'Position', [20 380 140 20], 'Text', 'Start Frequency (Hz)');
    fStart = uislider(fig, 'Position', [170 390 200 3], ...
        'Limits', [100 5000], 'Value', 2000);

    % End Frequency
    uilabel(fig, 'Position', [20 330 140 20], 'Text', 'End Frequency (Hz)');
    fEnd = uislider(fig, 'Position', [170 340 200 3], ...
        'Limits', [50 2000], 'Value', 200);

    % Duration
    uilabel(fig, 'Position', [20 280 140 20], 'Text', 'Duration (s)');
    duration = uislider(fig, 'Position', [170 290 200 3], ...
        'Limits', [0.05 1], 'Value', 0.3);

    % Decay
    uilabel(fig, 'Position', [20 230 140 20], 'Text', 'Decay');
    decay = uislider(fig, 'Position', [170 240 200 3], ...
        'Limits', [1 20], 'Value', 10);

    % Vibrato Depth
    uilabel(fig, 'Position', [20 180 140 20], 'Text', 'Vibrato Depth');
    vibDepth = uislider(fig, 'Position', [170 190 200 3], ...
        'Limits', [0 200], 'Value', 0);

    % Vibrato Rate
    uilabel(fig, 'Position', [20 130 140 20], 'Text', 'Vibrato Rate (Hz)');
    vibRate = uislider(fig, 'Position', [170 140 200 3], ...
        'Limits', [1 100], 'Value', 30);

    % --- Waveform Selector ---
    uilabel(fig, 'Position', [20 90 140 20], 'Text', 'Waveform');
    waveform = uidropdown(fig, ...
        'Position', [170 90 200 22], ...
        'Items', {'sine', 'square', 'sawtooth', 'triangle'}, ...
        'Value', 'sine');

    % Play Button
    btn = uibutton(fig, 'push', ...
        'Text', 'Play Laser', ...
        'Position', [130 30 160 40], ...
        'ButtonPushedFcn', @(btn,event) generateSound());

    % --- Sound generation ---
    function generateSound()
        fs = 44100;
        t = 0:1/fs:duration.Value;

        % Frequency sweep
        f = linspace(fStart.Value, fEnd.Value, length(t));

        % Vibrato
        vib = vibDepth.Value * sin(2*pi*vibRate.Value*t);
        f = f + vib;

        % Phase integration
        phase = 2*pi*cumsum(f)/fs;

        % --- Waveform selection ---
        switch waveform.Value
            case 'sine'
                y = sin(phase);

            case 'square'
                y = square(phase);

            case 'sawtooth'
                y = sawtooth(phase);

            case 'triangle'
                y = sawtooth(phase, 0.5); % 0.5 = triangle
        end

        % Envelope
        env = exp(-decay.Value * t);
        y = y .* env;

        % Normalize
        y = y / max(abs(y));

        % Play
        sound(y, fs);
    end

end