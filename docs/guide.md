# DC Circuit Solver — User Guide & AI Prompt


---

## 1. Input Format Rules

* **Ground Node:** Always label the reference/ground node as `0`.
* **Other Nodes:** Number sequentially starting from `1` (`1, 2, 3, ..., N`) with no skipped numbers.
* **First Line:** The total number of non-ground nodes (`N`).
* **Elements:** One element per line in the format `TYPE a b value` using uppercase letters only:

| Element | Format | Convention |
| :--- | :--- | :--- |
| **Resistor** | `R a b value` | Resistor between node `a` and node `b` (`value > 0`) |
| **Voltage Source** | `V a b value` | `V(a) - V(b) = value` (`a` is `+`, `b` is `-`) |
| **Current Source** | `I a b value` | Current flows **from** node `a` (tail) **to** node `b` (head) through the source |

* **Units:** Convert all values to base SI units (**Ohms**, **Volts**, **Amps**) without unit letters (e.g., `2000` instead of `2k`, `0.005` instead of `5m`).
* **Finish:** Type `end` on the last line.[cite: 10]

---

## 2. Ready-to-Use AI Prompt

Use this prompt along with your DC circuit image to generate the exact input for the code and avoid formatting errors:

```text
Analyze the attached DC circuit image and convert it into a plain-text netlist matching this exact format:
Rules:
1. Choose one reference/ground node and label it 0. Number all other nodes sequentially starting from 1 (1, 2, 3, ..., N) with no skipped numbers.
2. Output ONLY independent resistors (R), independent voltage sources (V), and independent current sources (I). Use uppercase letters R, V, I only.
3. Convert all values to base SI units (Ohms, Volts, Amps). Do NOT include unit letters (e.g., write 2000 instead of 2k, and 0.005 instead of 5m).
4. Strictly follow this polarity/direction convention for each line `type a b value`:
   - R a b value : resistor between node a and node b (value must be > 0).
   - V a b value : independent voltage source where `a` is the POSITIVE (+) terminal, `b` is the NEGATIVE (-) terminal, and value is the voltage in Volts.
   - I a b value : independent current source where the current flows FROM node `a` (tail of arrow) TO node `b` (head of arrow), and value is the current in Amps.
5. Do not add any extra text, comments, or headers inside the code block.
Output format:
First line: the total number of non-ground nodes (N).
Following lines: one element per line in the format `type a b value`.
Last line: `end`
```

---

## 3. Example Output

```text
2
V 1 0 12
R 1 2 1000
R 2 0 2000
end
```