# Function generators
These produce various waveforms over a range of frequencies or periods. They are implemented as low-frequency oscillators, which is why period — rather than frequency — is specifiable.  
Periodic and non-periodic waveforms can be produced. Periodic waveforms repeat their exact shape at regular time intervals. Non-periodic (aperiodic) waveforms never repeat their exact shape at any regular time interval.    
The function generators are capable of frequency modulation, with smooth transition between frequencies.

<p align="left">
<img src="images/screenshots/function_generators_fixed_period.png" style="margin-right: 10px;"/>
<img src="images/screenshots/function_generators_variable_period.png"/>
</p>

- **Waveform:** Selects the waveform produced by this function generator. Supported waveforms are sine, square, triangle, sawtooth, pulse, and random.
- **Period mode:** Fixed or variable period. When set to Fixed, the waveform's period is constant. When set to variable, the waveform's period or frequency can be varied (modulated).
- **Period:** Specifies the period of the waveform i.e. the time for one complete cycle.
- **Phase mode:** Auto or Fixed. When set to Auto, the generator performs automatic phase compensation for smooth transitions when adjusting the period. When set to Fixed, the user can explicitly specify the phase of the waveform.
- **Phase:** Can be set between 0 and 360 degrees. This setting controls the waveform’s position in its cycle relative to the system's internal time reference. If the phase mode is set to Auto, the Sync button is shown instead.
- **Min period, Max period:** Applicable to variable period. Sets the minimum and maximum period of the modulated waveform.
- **Modulator:** Specifies the source that modulates the period of the waveform, or the interval of the random generator.
- **Reverse:** Reverses the direction of the modulator source.
- **Width mode:** Applicable to the Pulse waveform. Fixed or Variable width. Variable width allows the width of the pulse to be modulated, effectively performing Pulse Width Modulation.
- **Width:** Applicable to the Pulse waveform. Specifies the width, i.e. the high time of the pulse.
- **Interval mode:** Applicable to the Random waveform. Fixed or Variable interval. Variable interval allows modulating the time interval at which new values are randomly generated.
- **Min interval, Max interval:** Applicable to the Random waveform when Interval mode is set to Variable. Sets the minimum and maximum interval between generating a new random value, when being modulated.

## Usage examples
Below are some examples making use of function generators.

- [Servo tester](./mixer.md#section_id_servo_tester)  
- [Random servo motion generator](./mixer.md#section_id_random_servo_motion_generator)  
- [Random servo motion generator - advanced](./mixer.md#section_id_random_servo_motion_advanced)

---

Back to [user guide](user_guide.md).