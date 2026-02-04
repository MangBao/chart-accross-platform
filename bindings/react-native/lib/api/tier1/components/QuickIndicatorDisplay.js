"use strict";
var __importDefault = (this && this.__importDefault) || function (mod) {
    return (mod && mod.__esModule) ? mod : { "default": mod };
};
Object.defineProperty(exports, "__esModule", { value: true });
exports.QuickIndicatorDisplay = void 0;
const react_1 = __importDefault(require("react"));
const react_native_1 = require("react-native");
const QuickIndicatorDisplay = ({ name, value, previousValue, decimals = 2, color = '#1f77b4', status = 'success', error }) => {
    const formattedValue = value !== null ? value.toFixed(decimals) : 'N/A';
    const change = value !== null && previousValue !== null && previousValue !== undefined
        ? ((value - previousValue) / Math.abs(previousValue) * 100).toFixed(2)
        : null;
    const changeColor = change && parseFloat(change) > 0 ? '#4CAF50' : '#f44336';
    return (<react_native_1.View style={styles.container}>
      <react_native_1.View style={styles.header}>
        <react_native_1.Text style={styles.name}>{name}</react_native_1.Text>
        {status === 'error' && (<react_native_1.Text style={styles.error}>❌ {error || 'Error'}</react_native_1.Text>)}
      </react_native_1.View>
      
      <react_native_1.View style={styles.content}>
        <react_native_1.Text style={[styles.value, { color }]}>
          {formattedValue}
        </react_native_1.Text>
        
        {change !== null && (<react_native_1.Text style={[styles.change, { color: changeColor }]}>
            {parseFloat(change) > 0 ? '↑' : '↓'} {change}%
          </react_native_1.Text>)}
      </react_native_1.View>
    </react_native_1.View>);
};
exports.QuickIndicatorDisplay = QuickIndicatorDisplay;
const styles = react_native_1.StyleSheet.create({
    container: {
        padding: 12,
        backgroundColor: '#fff',
        borderRadius: 8,
        marginVertical: 6,
        borderLeftWidth: 4,
        borderLeftColor: '#1f77b4'
    },
    header: {
        flexDirection: 'row',
        justifyContent: 'space-between',
        alignItems: 'center'
    },
    name: {
        fontSize: 12,
        fontWeight: '600',
        color: '#666'
    },
    error: {
        fontSize: 10,
        color: '#f44336'
    },
    content: {
        flexDirection: 'row',
        justifyContent: 'space-between',
        alignItems: 'baseline',
        marginTop: 8
    },
    value: {
        fontSize: 18,
        fontWeight: 'bold'
    },
    change: {
        fontSize: 12,
        fontWeight: '600'
    }
});
//# sourceMappingURL=QuickIndicatorDisplay.js.map